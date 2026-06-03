#ifndef MCC_BUILTINS_H
#define MCC_BUILTINS_H

#include <mcc/common.h>

/*
 * MCC builtin subsystem
 * ---------------------
 *
 * Builtins are split by responsibility so adding a new compiler intrinsic does
 * not require growing the expression parser. Declaration-style builtins register
 * ordinary function symbols in the global scope, while expression-style builtins
 * build dedicated AST nodes or constant expressions directly.
 */

extern Obj *mcc_builtin_alloca;

void mcc_declare_builtin_functions(void);
Node *mcc_parse_builtin_primary(Token **rest, Token *tok);

#endif
