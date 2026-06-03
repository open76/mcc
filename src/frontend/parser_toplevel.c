#include "parser_internal.h"

Token *parse_typedef(Token *tok, Type *basety) {
  bool first = true;

  while (!consume(&tok, tok, ";")) {
    if (!first)
      tok = skip(tok, ",");
    first = false;

    Type *ty = declarator(&tok, tok, basety);
    tok = gnu_attribute_sequence(tok, NULL, ty);
    if (!ty->name)
      error_tok(ty->name_pos, "typedef name omitted");
    push_scope(get_ident(ty->name))->type_def = ty;
  }
  return tok;
}

void create_param_lvars(Type *param) {
  if (param) {
    create_param_lvars(param->next);
    if (!param->name)
      error_tok(param->name_pos, "parameter name omitted");
    Obj *var = new_lvar(get_ident(param->name), param);
    var->tok = param->name;
  }
}

// This function matches gotos or labels-as-values with labels.
//
// We cannot resolve gotos as we parse a function because gotos
// can refer a label that appears later in the function.
// So, we need to do this after we parse the entire function.
void resolve_goto_labels(void) {
  for (Node *x = gotos; x; x = x->goto_next) {
    for (Node *y = labels; y; y = y->goto_next) {
      if (!strcmp(x->label, y->label)) {
        x->unique_label = y->unique_label;
        break;
      }
    }

    if (x->unique_label == NULL)
      error_tok(x->tok->next, "use of undeclared label");
  }

  gotos = labels = NULL;
}


static bool node_uses_alloca(Node *node) {
  if (!node)
    return false;
  if (node->kind == ND_FUNCALL && node->lhs && node->lhs->kind == ND_VAR &&
      node->lhs->var == mcc_builtin_alloca)
    return true;
  if (node_uses_alloca(node->lhs) || node_uses_alloca(node->rhs) ||
      node_uses_alloca(node->cond) || node_uses_alloca(node->then) ||
      node_uses_alloca(node->els) || node_uses_alloca(node->init) ||
      node_uses_alloca(node->inc) || node_uses_alloca(node->body) ||
      node_uses_alloca(node->args) || node_uses_alloca(node->cas_addr) ||
      node_uses_alloca(node->cas_old) || node_uses_alloca(node->cas_new))
    return true;
  return node_uses_alloca(node->next);
}

Obj *find_func(char *name) {
  Scope *sc = scope;
  while (sc->next)
    sc = sc->next;

  VarScope *sc2 = hashmap_get(&sc->vars, name);
  if (sc2 && sc2->var && sc2->var->is_function)
    return sc2->var;
  return NULL;
}

void mark_live(Obj *var) {
  if (!var->is_function || var->is_live)
    return;
  var->is_live = true;

  for (int i = 0; i < var->refs.len; i++) {
    Obj *fn = find_func(var->refs.data[i]);
    if (fn)
      mark_live(fn);
  }
}

static bool expr_does_not_return(Node *node) {
  if (!node)
    return false;
  if (node->kind == ND_COMMA)
    return expr_does_not_return(node->rhs);
  if (node->kind != ND_FUNCALL || !node->lhs || node->lhs->kind != ND_VAR)
    return false;

  char *name = node->lhs->var->name;
  return !strcmp(name, "error") || !strcmp(name, "error_at") ||
         !strcmp(name, "error_tok") || !strcmp(name, "exit") ||
         !strcmp(name, "abort");
}

static bool stmt_returns(Node *node) {
  if (!node)
    return false;

  switch (node->kind) {
  case ND_RETURN:
  case ND_TRAP:
  case ND_UNREACHABLE:
    return true;
  case ND_EXPR_STMT:
    return expr_does_not_return(node->lhs);
  case ND_BLOCK: {
    bool ret = false;
    for (Node *n = node->body; n; n = n->next)
      ret = stmt_returns(n);
    return ret;
  }
  case ND_IF:
    return node->els && stmt_returns(node->then) && stmt_returns(node->els);
  case ND_FOR:
    return !node->cond;
  default:
    return false;
  }

  return false;
}

void warn_missing_return(Obj *fn) {
  if (!mcc_diagnostics_warning_enabled("return-type"))
    return;
  if (!fn || !fn->is_function || !fn->is_definition)
    return;
  if (fn->ty->return_ty->kind == TY_VOID)
    return;
  if (!strcmp(fn->name, "main"))
    return;
  if (!stmt_returns(fn->body))
    warn_tok(fn->tok, "control reaches end of non-void function [-Wreturn-type]");
}

void warn_unused_locals(Obj *fn) {
  if (!mcc_diagnostics_warning_enabled("unused"))
    return;
  for (Obj *var = fn->locals; var; var = var->next) {
    if (!var->name || !*var->name || !var->tok || var->is_used || var->is_maybe_unused)
      continue;
    warn_tok(var->tok, "unused variable '%s' [-Wunused]", var->name);
  }
}

Token *function(Token *tok, Type *basety, VarAttr *attr) {
  Type *ty = declarator(&tok, tok, basety);
  tok = gnu_attribute_sequence(tok, attr, ty);
  if (!ty->name)
    error_tok(ty->name_pos, "function name omitted");
  char *name_str = get_ident(ty->name);

  Obj *fn = find_func(name_str);
  if (fn) {
    // Redeclaration
    if (!fn->is_function)
      error_tok(tok, "redeclared as a different kind of symbol");
    if (fn->is_definition && equal(tok, "{"))
      error_tok(tok, "redefinition of %s", name_str);
    if (equal(tok, "{"))
      fn->tok = ty->name;
    if (!fn->is_static && attr->is_static)
      error_tok(tok, "static declaration follows a non-static declaration");
    fn->is_definition = fn->is_definition || equal(tok, "{");
  } else {
    fn = new_gvar(name_str, ty);
    fn->tok = ty->name;
    fn->is_function = true;
    fn->is_definition = equal(tok, "{");
    fn->is_static = attr->is_static || (attr->is_inline && !attr->is_extern);
    fn->is_inline = attr->is_inline;
  }

  fn->is_nodiscard = fn->is_nodiscard || attr->is_nodiscard;
  fn->is_maybe_unused = fn->is_maybe_unused || attr->is_maybe_unused;
  fn->is_root = !(fn->is_static && fn->is_inline);

  if (consume(&tok, tok, ";"))
    return tok;

  current_fn = fn;
  locals = NULL;
  enter_scope();
  create_param_lvars(ty->params);

  // A buffer for a struct/union return value is passed
  // as the hidden first parameter.
  Type *rty = ty->return_ty;
  if ((rty->kind == TY_STRUCT || rty->kind == TY_UNION) && rty->size > 16)
    new_lvar("", pointer_to(rty));

  fn->params = locals;

  if (ty->is_variadic)
    fn->va_area = new_lvar("__va_area__", array_of(ty_char, 136));

  tok = skip(tok, "{");

  // Each function scope exposes __func__ as a compiler-provided string.
  Obj *func_name =
    new_string_literal(fn->name, array_of(ty_char, strlen(fn->name) + 1));
  func_name->is_maybe_unused = true;
  push_scope("__func__")->var = func_name;

  // [GNU] __FUNCTION__ is yet another name of __func__.
  Obj *function_name =
    new_string_literal(fn->name, array_of(ty_char, strlen(fn->name) + 1));
  function_name->is_maybe_unused = true;
  push_scope("__FUNCTION__")->var = function_name;

  fn->body = compound_stmt(&tok, tok);
  if (node_uses_alloca(fn->body))
    fn->alloca_bottom = new_lvar("__alloca_size__", pointer_to(ty_char));
  fn->locals = locals;
  warn_missing_return(fn);
  warn_unused_locals(fn);
  leave_scope();
  resolve_goto_labels();
  return tok;
}

Token *global_variable(Token *tok, Type *basety, VarAttr *attr) {
  bool first = true;

  while (!consume(&tok, tok, ";")) {
    if (!first)
      tok = skip(tok, ",");
    first = false;

    Type *ty = declarator(&tok, tok, basety);
    tok = gnu_attribute_sequence(tok, attr, ty);
    if (!ty->name)
      error_tok(ty->name_pos, "variable name omitted");

    Obj *var = new_gvar(get_ident(ty->name), ty);
    var->tok = ty->name;
    var->is_maybe_unused = attr->is_maybe_unused;
    var->is_nodiscard = attr->is_nodiscard;
    var->is_definition = !attr->is_extern;
    var->is_static = attr->is_static;
    var->is_tls = attr->is_tls;
    if (attr->align)
      var->align = attr->align;

    if (equal(tok, "="))
      gvar_initializer(&tok, tok->next, var);
    else if (!attr->is_extern && !attr->is_tls)
      var->is_tentative = true;
  }
  return tok;
}

// Lookahead tokens and returns true if a given token is a start
// of a function definition or declaration.
bool is_function(Token *tok) {
  if (equal(tok, ";"))
    return false;

  Type dummy = {};
  Type *ty = declarator(&tok, tok, &dummy);
  return ty->kind == TY_FUNC;
}

// Remove redundant tentative definitions.
void scan_globals(void) {
  Obj head;
  Obj *cur = &head;

  for (Obj *var = globals; var; var = var->next) {
    if (!var->is_tentative) {
      cur = cur->next = var;
      continue;
    }

    // Find another definition of the same identifier.
    Obj *var2 = globals;
    for (; var2; var2 = var2->next)
      if (var != var2 && var2->is_definition && !strcmp(var->name, var2->name))
        break;

    // If there's another definition, the tentative definition
    // is redundant
    if (!var2)
      cur = cur->next = var;
  }

  cur->next = NULL;
  globals = head.next;
}

// program = (typedef | function-definition | global-variable)*
Obj *parse(Token *tok) {
  mcc_declare_builtin_functions();
  globals = NULL;

  while (tok->kind != TK_EOF) {
    VarAttr attr = {};
    tok = attribute_specifier_sequence(tok, &attr);
    tok = gnu_attribute_sequence(tok, &attr, NULL);

    if (equal(tok, "_Static_assert") || equal(tok, "static_assert")) {
      tok = static_assert_declaration(tok);
      continue;
    }

    Type *basety = declspec(&tok, tok, &attr);

    // Typedef
    if (attr.is_typedef) {
      tok = parse_typedef(tok, basety);
      continue;
    }

    // Function
    if (is_function(tok)) {
      tok = function(tok, basety, &attr);
      continue;
    }

    // Global variable
    tok = global_variable(tok, basety, &attr);
  }

  for (Obj *var = globals; var; var = var->next)
    if (var->is_root)
      mark_live(var);

  // Remove redundant tentative definitions.
  scan_globals();
  return globals;
}
