#include "builtin_internal.h"

typedef Node *BuiltinParser(Token **rest, Token *tok);

typedef struct {
  char *name;
  BuiltinParser *parse;
} BuiltinEntry;

static BuiltinEntry builtin_table[] = {
  {"__builtin_types_compatible_p", mcc_builtin_types_compatible_p},
  {"__builtin_reg_class", mcc_builtin_reg_class},
  {"__builtin_expect", mcc_builtin_expect},
  {"__builtin_va_start", mcc_builtin_va_start},
  {"__builtin_va_arg", mcc_builtin_va_arg},
  {"__builtin_compare_and_swap", mcc_builtin_compare_and_swap},
  {"__builtin_atomic_exchange", mcc_builtin_atomic_exchange},
  {"__builtin_unreachable", mcc_builtin_unreachable},
  {"__builtin_trap", mcc_builtin_trap},
};

Node *mcc_parse_builtin_primary(Token **rest, Token *tok) {
  for (int i = 0; i < sizeof(builtin_table) / sizeof(*builtin_table); i++) {
    BuiltinEntry *builtin = &builtin_table[i];
    if (equal(tok, builtin->name))
      return builtin->parse(rest, tok);
  }
  return NULL;
}
