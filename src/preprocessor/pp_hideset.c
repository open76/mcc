#include "pp_internal.h"

Hideset *pp_new_hideset(char *name) {
  Hideset *hs = calloc(1, sizeof(Hideset));
  hs->name = name;
  return hs;
}

Hideset *pp_hideset_union(Hideset *hs1, Hideset *hs2) {
  Hideset head = {};
  Hideset *cur = &head;

  for (; hs1; hs1 = hs1->next)
    cur = cur->next = pp_new_hideset(hs1->name);
  cur->next = hs2;
  return head.next;
}

bool pp_hideset_contains(Hideset *hs, char *s, int len) {
  for (; hs; hs = hs->next)
    if (strlen(hs->name) == len && !strncmp(hs->name, s, len))
      return true;
  return false;
}

Hideset *pp_hideset_intersection(Hideset *hs1, Hideset *hs2) {
  Hideset head = {};
  Hideset *cur = &head;

  for (; hs1; hs1 = hs1->next)
    if (pp_hideset_contains(hs2, hs1->name, strlen(hs1->name)))
      cur = cur->next = pp_new_hideset(hs1->name);
  return head.next;
}

Token *pp_add_hideset(Token *tok, Hideset *hs) {
  Token head = {};
  Token *cur = &head;

  for (; tok; tok = tok->next) {
    Token *t = pp_copy_token(tok);
    t->hideset = pp_hideset_union(t->hideset, hs);
    cur = cur->next = t;
  }
  return head.next;
}
