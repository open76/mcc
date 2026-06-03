#include "pp_internal.h"

static Token *handle_include(Token *start, Token *tok) {
  bool is_dquote;
  char *filename = pp_read_include_filename(&tok, tok->next, &is_dquote);

  if (filename[0] != '/' && is_dquote) {
    char *path = format("%s/%s", dirname(strdup(start->file->name)), filename);
    if (file_exists(path))
      return pp_include_file(tok, path, start->next->next);
  }

  char *path = search_include_paths(filename);
  return pp_include_file(tok, path ? path : filename, start->next->next);
}

static Token *handle_include_next(Token *start, Token *tok) {
  bool ignore;
  char *filename = pp_read_include_filename(&tok, tok->next, &ignore);
  char *path = pp_search_include_next(filename);
  return pp_include_file(tok, path ? path : filename, start->next->next);
}

static Token *handle_directive(Token *start, Token *tok) {
  if (equal(tok, "include"))
    return handle_include(start, tok);

  if (equal(tok, "include_next"))
    return handle_include_next(start, tok);

  if (equal(tok, "define")) {
    pp_read_macro_definition(&tok, tok->next);
    return tok;
  }

  if (equal(tok, "undef")) {
    tok = tok->next;
    if (tok->kind != TK_IDENT)
      error_tok(tok, "macro name must be an identifier");
    undef_macro(strndup(tok->loc, tok->len));
    return pp_skip_line(tok->next);
  }

  if (equal(tok, "if")) {
    long val = pp_eval_const_expr(&tok, tok);
    pp_push_cond_incl(start, val);
    return val ? tok : pp_skip_cond_incl(tok);
  }

  if (equal(tok, "ifdef")) {
    bool defined = pp_find_macro(tok->next);
    pp_push_cond_incl(tok, defined);
    tok = pp_skip_line(tok->next->next);
    return defined ? tok : pp_skip_cond_incl(tok);
  }

  if (equal(tok, "ifndef")) {
    bool defined = pp_find_macro(tok->next);
    pp_push_cond_incl(tok, !defined);
    tok = pp_skip_line(tok->next->next);
    return defined ? pp_skip_cond_incl(tok) : tok;
  }

  if (equal(tok, "elif")) {
    if (!cond_incl || cond_incl->ctx == IN_ELSE)
      error_tok(start, "stray #elif");
    cond_incl->ctx = IN_ELIF;

    if (!cond_incl->included && pp_eval_const_expr(&tok, tok)) {
      cond_incl->included = true;
      return tok;
    }
    return pp_skip_cond_incl(tok);
  }

  if (equal(tok, "else")) {
    if (!cond_incl || cond_incl->ctx == IN_ELSE)
      error_tok(start, "stray #else");
    cond_incl->ctx = IN_ELSE;
    tok = pp_skip_line(tok->next);
    return cond_incl->included ? pp_skip_cond_incl(tok) : tok;
  }

  if (equal(tok, "endif")) {
    if (!cond_incl)
      error_tok(start, "stray #endif");
    cond_incl = cond_incl->next;
    return pp_skip_line(tok->next);
  }

  if (equal(tok, "line")) {
    pp_read_line_marker(&tok, tok->next);
    return tok;
  }

  if (tok->kind == TK_PP_NUM) {
    pp_read_line_marker(&tok, tok);
    return tok;
  }

  if (equal(tok, "pragma") && equal(tok->next, "once")) {
    hashmap_put(&pragma_once, tok->file->name, (void *)1);
    return pp_skip_line(tok->next->next);
  }

  if (equal(tok, "pragma")) {
    do {
      tok = tok->next;
    } while (!tok->at_bol);
    return tok;
  }

  if (equal(tok, "error"))
    error_tok(tok, "error");

  if (tok->at_bol)
    return tok;

  error_tok(tok, "invalid preprocessor directive");
}

Token *pp_preprocess2(Token *tok) {
  Token head = {};
  Token *cur = &head;

  while (tok->kind != TK_EOF) {
    if (pp_expand_macro(&tok, tok))
      continue;

    if (!pp_is_hash(tok)) {
      tok->line_delta = tok->file->line_delta;
      tok->filename = tok->file->display_name;
      cur = cur->next = tok;
      tok = tok->next;
      continue;
    }

    Token *start = tok;
    tok = handle_directive(start, tok->next);
  }

  cur->next = tok;
  return head.next;
}

Token *preprocess(Token *tok) {
  tok = pp_preprocess2(tok);
  if (cond_incl)
    error_tok(cond_incl->tok, "unterminated conditional directive");
  convert_pp_tokens(tok);
  pp_join_adjacent_string_literals(tok);

  for (Token *t = tok; t; t = t->next)
    t->line_no += t->line_delta;
  return tok;
}
