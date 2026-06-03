#ifndef MCC_FRONTEND_BUILTIN_INTERNAL_H
#define MCC_FRONTEND_BUILTIN_INTERNAL_H

#include "parser_internal.h"
#include <mcc/builtins.h>

Node *mcc_builtin_types_compatible_p(Token **rest, Token *tok);
Node *mcc_builtin_reg_class(Token **rest, Token *tok);
Node *mcc_builtin_expect(Token **rest, Token *tok);
Node *mcc_builtin_va_start(Token **rest, Token *tok);
Node *mcc_builtin_va_arg(Token **rest, Token *tok);
Node *mcc_builtin_compare_and_swap(Token **rest, Token *tok);
Node *mcc_builtin_atomic_exchange(Token **rest, Token *tok);
Node *mcc_builtin_unreachable(Token **rest, Token *tok);
Node *mcc_builtin_trap(Token **rest, Token *tok);

#endif
