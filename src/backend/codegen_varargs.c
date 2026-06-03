#include "codegen_internal.h"

static int va_reg_class(Type *ty) {
  if (is_integer(ty) || ty->kind == TY_PTR)
    return 0;
  if (is_flonum(ty))
    return 1;
  return 2;
}

static void align_rax_to(int align) {
  if (align <= 8)
    return;
  println("  add $%d, %%rax", align - 1);
  println("  and $-%d, %%rax", align);
}

void gen_va_start(Node *node) {
  (void)node->rhs;
  add_type(node->lhs);
  gen_expr(node->lhs);
  println("  mov %%rax, %%rdi");
  println("  lea %d(%%rbp), %%rsi", cg_current_fn->va_area->offset);
  println("  mov 0(%%rsi), %%rax");
  println("  mov %%rax, 0(%%rdi)");
  println("  mov 8(%%rsi), %%rax");
  println("  mov %%rax, 8(%%rdi)");
  println("  mov 16(%%rsi), %%rax");
  println("  mov %%rax, 16(%%rdi)");
}

static void gen_va_arg_overflow(Type *ty, int label) {
  println(".L.va.overflow.%d:", label);
  println("  mov 8(%%rdi), %%rax");
  align_rax_to(ty->align);
  println("  lea %d(%%rax), %%rdx", align_to(ty->size, 8));
  println("  mov %%rdx, 8(%%rdi)");
  load(ty);
}

void gen_va_arg(Node *node) {
  Type *ty = node->va_arg_ty;
  int klass = va_reg_class(ty);
  int label = count();

  add_type(node->lhs);
  gen_expr(node->lhs);
  println("  mov %%rax, %%rdi");

  if (klass == 2) {
    gen_va_arg_overflow(ty, label);
    return;
  }

  int off = klass == 0 ? 0 : 4;
  int limit = klass == 0 ? 48 : 112;
  println("  mov %d(%%rdi), %%eax", off);
  println("  cmp $%d, %%eax", limit);
  println("  jae .L.va.overflow.%d", label);
  println("  mov 16(%%rdi), %%rdx");
  println("  add %%rdx, %%rax");
  println("  addl $8, %d(%%rdi)", off);
  load(ty);
  println("  jmp .L.va.end.%d", label);
  gen_va_arg_overflow(ty, label);
  println(".L.va.end.%d:", label);
}
