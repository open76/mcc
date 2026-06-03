#include "parser_internal.h"
#include <mcc/builtins.h>

Obj *mcc_builtin_alloca;

static Obj *declare_builtin(char *scope_name, char *symbol_name, Type *ty) {
  Obj *fn = new_gvar(symbol_name, ty);
  fn->is_function = true;
  fn->is_definition = false;
  fn->is_static = false;
  push_scope(scope_name)->var = fn;
  return fn;
}

static Type *make_memcpy_type(Type *size_ty) {
  Type *ty = func_type(pointer_to(ty_void));
  ty->params = pointer_to(ty_void);
  ty->params->next = pointer_to(ty_void);
  ty->params->next->next = copy_type(size_ty);
  return ty;
}

static Type *make_memset_type(Type *size_ty) {
  Type *ty = func_type(pointer_to(ty_void));
  ty->params = pointer_to(ty_void);
  ty->params->next = copy_type(ty_int);
  ty->params->next->next = copy_type(size_ty);
  return ty;
}

void mcc_declare_builtin_functions(void) {
  Type *alloca_ty = func_type(pointer_to(ty_void));
  alloca_ty->params = copy_type(ty_int);
  mcc_builtin_alloca = declare_builtin("alloca", "alloca", alloca_ty);

  Type *size_ty = ty_ulong;
  declare_builtin("__builtin_memcpy", "memcpy", make_memcpy_type(size_ty));
  declare_builtin("__builtin_memset", "memset", make_memset_type(size_ty));
}
