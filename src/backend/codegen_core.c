#include "codegen_internal.h"

FILE *output_file;
int depth;
char *argreg8[] = {"%dil", "%sil", "%dl", "%cl", "%r8b", "%r9b"};
char *argreg16[] = {"%di", "%si", "%dx", "%cx", "%r8w", "%r9w"};
char *argreg32[] = {"%edi", "%esi", "%edx", "%ecx", "%r8d", "%r9d"};
char *argreg64[] = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
Obj *cg_current_fn;

void emit_inline_asm_template(char *template) {
  fprintf(output_file, "  ");
  for (char *p = template; *p; p++) {
    if (p[0] == '%' && p[1] == '%')
      p++;
    fputc(*p, output_file);
  }
  fputc('\n', output_file);
}
__attribute__((format(printf, 1, 2)))
void println(char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vfprintf(output_file, fmt, ap);
  va_end(ap);
  fprintf(output_file, "\n");
}

int count(void) {
  static int i = 1;
  return i++;
}

void push(void) {
  println("  push %%rax");
  depth++;
}

void pop(char *arg) {
  println("  pop %s", arg);
  depth--;
}

void pushf(void) {
  println("  sub $8, %%rsp");
  println("  movsd %%xmm0, (%%rsp)");
  depth++;
}

void popf(int reg) {
  println("  movsd (%%rsp), %%xmm%d", reg);
  println("  add $8, %%rsp");
  depth--;
}

// Round up `n` to the nearest multiple of `align`. For instance,
// align_to(5, 8) returns 8 and align_to(11, 8) returns 16.
int align_to(int n, int align) {
  return (n + align - 1) / align * align;
}

char *reg_dx(int sz) {
  switch (sz) {
  case 1: return "%dl";
  case 2: return "%dx";
  case 4: return "%edx";
  case 8: return "%rdx";
  }
  unreachable();
}

char *reg_ax(int sz) {
  switch (sz) {
  case 1: return "%al";
  case 2: return "%ax";
  case 4: return "%eax";
  case 8: return "%rax";
  }
  unreachable();
}

// Compute the absolute address of a given node.


void emit_copy_from_rax_to_rdi(int size) {
  int off = 0;
  while (size - off >= 8) {
    println("  mov %d(%%rax), %%r8", off);
    println("  mov %%r8, %d(%%rdi)", off);
    off += 8;
  }
  if (size - off >= 4) {
    println("  mov %d(%%rax), %%r8d", off);
    println("  mov %%r8d, %d(%%rdi)", off);
    off += 4;
  }
  if (size - off >= 2) {
    println("  mov %d(%%rax), %%r8w", off);
    println("  mov %%r8w, %d(%%rdi)", off);
    off += 2;
  }
  if (size - off) {
    println("  mov %d(%%rax), %%r8b", off);
    println("  mov %%r8b, %d(%%rdi)", off);
  }
}

void emit_zero_bytes(int size, int offset_reg_is_rbp, int offset) {
  const char *base = offset_reg_is_rbp ? "%rbp" : "%rdi";
  int off = 0;
  while (size - off >= 8) {
    println("  movq $0, %d(%s)", offset + off, base);
    off += 8;
  }
  if (size - off >= 4) {
    println("  movl $0, %d(%s)", offset + off, base);
    off += 4;
  }
  if (size - off >= 2) {
    println("  movw $0, %d(%s)", offset + off, base);
    off += 2;
  }
  if (size - off)
    println("  movb $0, %d(%s)", offset + off, base);
}
