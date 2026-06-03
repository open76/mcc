#include "builtin_internal.h"

Node *mcc_builtin_va_start(Token **rest, Token *tok) {
  Token *start = tok;
  if (!current_fn || !current_fn->va_area)
    error_tok(tok, "__builtin_va_start used in a non-variadic function");

  Node *node = new_node(ND_VA_START, start);
  tok = skip(tok->next, "(");
  node->lhs = assign(&tok, tok);
  tok = skip(tok, ",");
  node->rhs = assign(&tok, tok);
  *rest = skip(tok, ")");
  node->ty = ty_void;
  return node;
}

Node *mcc_builtin_va_arg(Token **rest, Token *tok) {
  Node *node = new_node(ND_VA_ARG, tok);
  tok = skip(tok->next, "(");
  node->lhs = assign(&tok, tok);
  tok = skip(tok, ",");
  node->va_arg_ty = typename(&tok, tok);
  *rest = skip(tok, ")");
  node->ty = node->va_arg_ty;
  return node;
}
