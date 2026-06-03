#include "builtin_internal.h"

Node *mcc_builtin_compare_and_swap(Token **rest, Token *tok) {
  Node *node = new_node(ND_CAS, tok);
  tok = skip(tok->next, "(");
  node->cas_addr = assign(&tok, tok);
  tok = skip(tok, ",");
  node->cas_old = assign(&tok, tok);
  tok = skip(tok, ",");
  node->cas_new = assign(&tok, tok);
  *rest = skip(tok, ")");
  return node;
}

Node *mcc_builtin_atomic_exchange(Token **rest, Token *tok) {
  Node *node = new_node(ND_EXCH, tok);
  tok = skip(tok->next, "(");
  node->lhs = assign(&tok, tok);
  tok = skip(tok, ",");
  node->rhs = assign(&tok, tok);
  *rest = skip(tok, ")");
  return node;
}
