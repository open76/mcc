#include "parser_internal.h"

static void parse_standard_attribute(Token **rest, Token *tok, VarAttr *attr) {
  if (tok->kind != TK_IDENT)
    error_tok(tok, "expected attribute name");

  bool nodiscard = equal(tok, "nodiscard");
  bool maybe_unused = equal(tok, "maybe_unused");
  Token *name = tok;
  tok = tok->next;

  // C23 allows optional attribute arguments for some attributes, e.g.
  // [[nodiscard("reason")]]. MCC parses and preserves the semantic
  // attribute bit, but does not yet store the optional message.
  if (equal(tok, "(")) {
    int depth = 1;
    tok = tok->next;
    while (depth > 0) {
      if (tok->kind == TK_EOF)
        error_tok(name, "unclosed attribute argument list");
      if (equal(tok, "("))
        depth++;
      else if (equal(tok, ")"))
        depth--;
      tok = tok->next;
    }
  }

  if (nodiscard) {
    if (attr)
      attr->is_nodiscard = true;
  } else if (maybe_unused) {
    if (attr)
      attr->is_maybe_unused = true;
  } else {
    // Unknown standard attributes are ignored as required by the C attribute
    // model. This keeps source compatibility without pretending semantics.
    note_tok(name, "ignoring unknown standard attribute");
  }

  *rest = tok;
}

Token *attribute_specifier_sequence(Token *tok, VarAttr *attr) {
  while (equal(tok, "[") && equal(tok->next, "[")) {
    tok = tok->next->next;
    bool first = true;

    while (!(equal(tok, "]") && equal(tok->next, "]"))) {
      if (!first)
        tok = skip(tok, ",");
      first = false;
      parse_standard_attribute(&tok, tok, attr);
    }

    tok = tok->next->next;
  }
  return tok;
}

static Token *skip_attribute_arguments(Token *tok) {
  if (!equal(tok, "("))
    return tok;

  int depth = 1;
  tok = tok->next;
  while (depth > 0) {
    if (tok->kind == TK_EOF)
      error_tok(tok, "unclosed GNU attribute argument list");
    if (equal(tok, "("))
      depth++;
    else if (equal(tok, ")"))
      depth--;
    tok = tok->next;
  }
  return tok;
}

static Token *parse_gnu_attribute(Token *tok, VarAttr *attr, Type *ty) {
  Token *name = tok;
  if (tok->kind != TK_IDENT && tok->kind != TK_KEYWORD)
    error_tok(tok, "expected GNU attribute name");

  if (equal(tok, "unused") || equal(tok, "__unused__")) {
    if (attr)
      attr->is_maybe_unused = true;
    return skip_attribute_arguments(tok->next);
  }

  if (equal(tok, "warn_unused_result") || equal(tok, "__warn_unused_result__")) {
    if (attr)
      attr->is_nodiscard = true;
    return skip_attribute_arguments(tok->next);
  }

  if (equal(tok, "packed") || equal(tok, "__packed__")) {
    if (ty)
      ty->is_packed = true;
    return skip_attribute_arguments(tok->next);
  }

  if (equal(tok, "aligned") || equal(tok, "__aligned__")) {
    tok = tok->next;
    if (equal(tok, "(")) {
      int align = const_expr(&tok, tok->next);
      tok = skip(tok, ")");
      if (attr)
        attr->align = align;
      if (ty)
        ty->align = align;
      return tok;
    }
    if (attr)
      attr->align = MAX(attr->align, 16);
    if (ty)
      ty->align = MAX(ty->align, 16);
    return tok;
  }

  // Accepted declaration attributes that do not yet require backend changes.
  if (equal(tok, "used") || equal(tok, "__used__") ||
      equal(tok, "noreturn") || equal(tok, "__noreturn__") ||
      equal(tok, "noinline") || equal(tok, "always_inline") ||
      equal(tok, "pure") || equal(tok, "const") ||
      equal(tok, "visibility") || equal(tok, "section"))
    return skip_attribute_arguments(tok->next);

  note_tok(name, "ignoring unknown GNU attribute");
  return skip_attribute_arguments(tok->next);
}

Token *gnu_attribute_sequence(Token *tok, VarAttr *attr, Type *ty) {
  while (consume(&tok, tok, "__attribute__")) {
    tok = skip(tok, "(");
    tok = skip(tok, "(");

    bool first = true;
    while (!consume(&tok, tok, ")")) {
      if (!first)
        tok = skip(tok, ",");
      first = false;
      tok = parse_gnu_attribute(tok, attr, ty);
    }

    tok = skip(tok, ")");
  }
  return tok;
}

Token *static_assert_declaration(Token *tok) {
  Token *start = tok;
  tok = skip(tok->next, "(");
  int64_t ok = const_expr(&tok, tok);

  char *message = "static assertion failed";
  if (equal(tok, ",")) {
    tok = tok->next;
    if (tok->kind != TK_STR)
      error_tok(tok, "expected string literal");
    message = tok->str;
    tok = tok->next;
  }

  tok = skip(tok, ")");
  tok = skip(tok, ";");

  if (!ok)
    error_tok(start, "%s", message);
  return tok;
}
