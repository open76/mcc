#include "pp_internal.h"

char *search_include_paths(char *filename) {
  if (filename[0] == '/')
    return filename;

  static HashMap cache;
  char *cached = hashmap_get(&cache, filename);
  if (cached)
    return cached;

  for (int i = 0; i < include_paths.len; i++) {
    char *path = format("%s/%s", include_paths.data[i], filename);
    if (!file_exists(path))
      continue;
    hashmap_put(&cache, filename, path);
    include_next_idx = i + 1;
    return path;
  }
  return NULL;
}

char *pp_search_include_next(char *filename) {
  for (; include_next_idx < include_paths.len; include_next_idx++) {
    char *path = format("%s/%s", include_paths.data[include_next_idx], filename);
    if (file_exists(path))
      return path;
  }
  return NULL;
}

char *pp_read_include_filename(Token **rest, Token *tok, bool *is_dquote) {
  if (tok->kind == TK_STR) {
    *is_dquote = true;
    *rest = pp_skip_line(tok->next);
    return strndup(tok->loc + 1, tok->len - 2);
  }

  if (equal(tok, "<")) {
    Token *start = tok;
    for (; !equal(tok, ">"); tok = tok->next)
      if (tok->at_bol || tok->kind == TK_EOF)
        error_tok(tok, "expected '>'");

    *is_dquote = false;
    *rest = pp_skip_line(tok->next);
    return pp_join_tokens(start->next, tok);
  }

  if (tok->kind == TK_IDENT) {
    Token *tok2 = pp_preprocess2(pp_copy_line(rest, tok));
    return pp_read_include_filename(&tok2, tok2, is_dquote);
  }

  error_tok(tok, "expected a filename");
}

static char *detect_include_guard(Token *tok) {
  if (!pp_is_hash(tok) || !equal(tok->next, "ifndef"))
    return NULL;
  tok = tok->next->next;

  if (tok->kind != TK_IDENT)
    return NULL;

  char *macro = strndup(tok->loc, tok->len);
  tok = tok->next;

  if (!pp_is_hash(tok) || !equal(tok->next, "define") || !equal(tok->next->next, macro))
    return NULL;

  while (tok->kind != TK_EOF) {
    if (!pp_is_hash(tok)) {
      tok = tok->next;
      continue;
    }

    if (equal(tok->next, "endif") && tok->next->next->kind == TK_EOF)
      return macro;

    if (equal(tok, "if") || equal(tok, "ifdef") || equal(tok, "ifndef"))
      tok = pp_skip_cond_incl(tok->next);
    else
      tok = tok->next;
  }
  return NULL;
}

Token *pp_include_file(Token *tok, char *path, Token *filename_tok) {
  if (hashmap_get(&pragma_once, path))
    return tok;

  static HashMap include_guards;
  char *guard_name = hashmap_get(&include_guards, path);
  if (guard_name && hashmap_get(&macros, guard_name))
    return tok;

  Token *tok2 = tokenize_file(path);
  if (!tok2)
    error_tok(filename_tok, "%s: cannot open file: %s", path, strerror(errno));

  guard_name = detect_include_guard(tok2);
  if (guard_name)
    hashmap_put(&include_guards, path, guard_name);

  return pp_append(tok2, tok);
}

void pp_read_line_marker(Token **rest, Token *tok) {
  Token *start = tok;
  tok = preprocess(pp_copy_line(rest, tok));

  if (tok->kind != TK_NUM || tok->ty->kind != TY_INT)
    error_tok(tok, "invalid line marker");
  start->file->line_delta = tok->val - start->line_no;

  tok = tok->next;
  if (tok->kind == TK_EOF)
    return;

  if (tok->kind != TK_STR)
    error_tok(tok, "filename expected");
  start->file->display_name = tok->str;
}
