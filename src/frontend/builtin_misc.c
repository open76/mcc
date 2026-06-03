#include "builtin_internal.h"

Node *mcc_builtin_types_compatible_p(Token **rest, Token *tok) {
  Token *start = tok;
  tok = skip(tok->next, "(");
  Type *t1 = typename(&tok, tok);
  tok = skip(tok, ",");
  Type *t2 = typename(&tok, tok);
  *rest = skip(tok, ")");
  return new_num(is_compatible(t1, t2), start);
}

Node *mcc_builtin_reg_class(Token **rest, Token *tok) {
  Token *start = tok;
  tok = skip(tok->next, "(");
  Type *ty = typename(&tok, tok);
  *rest = skip(tok, ")");

  if (is_integer(ty) || ty->kind == TY_PTR)
    return new_num(0, start);
  if (is_flonum(ty))
    return new_num(1, start);
  return new_num(2, start);
}

Node *mcc_builtin_expect(Token **rest, Token *tok) {
  tok = skip(tok->next, "(");
  Node *node = assign(&tok, tok);
  tok = skip(tok, ",");
  (void)assign(&tok, tok);
  *rest = skip(tok, ")");
  return node;
}

Node *mcc_builtin_unreachable(Token **rest, Token *tok) {
  Token *start = tok;
  tok = skip(tok->next, "(");
  *rest = skip(tok, ")");
  Node *node = new_node(ND_UNREACHABLE, start);
  node->ty = ty_void;
  return node;
}

Node *mcc_builtin_trap(Token **rest, Token *tok) {
  Token *start = tok;
  tok = skip(tok->next, "(");
  *rest = skip(tok, ")");
  Node *node = new_node(ND_TRAP, start);
  node->ty = ty_void;
  return node;
}
