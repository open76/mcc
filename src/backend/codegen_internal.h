#ifndef MCC_BACKEND_CODEGEN_INTERNAL_H
#define MCC_BACKEND_CODEGEN_INTERNAL_H

#include <mcc/common.h>

#define GP_MAX 6
#define FP_MAX 8

extern FILE *output_file;
extern int depth;
extern char *argreg8[];
extern char *argreg16[];
extern char *argreg32[];
extern char *argreg64[];
extern Obj *cg_current_fn;

void println(char *fmt, ...) __attribute__((format(printf, 1, 2)));
int count(void);
void push(void);
void pop(char *arg);
void pushf(void);
void popf(int reg);
char *reg_dx(int sz);
char *reg_ax(int sz);

void emit_inline_asm_template(char *template);
void gen_va_start(Node *node);
void gen_va_arg(Node *node);
void gen_addr(Node *node);
void load(Type *ty);
void store(Type *ty);
void cmp_zero(Type *ty);
void cg_cast(Type *from, Type *to);
bool has_flonum(Type *ty, int lo, int hi, int offset);
bool has_flonum1(Type *ty);
bool has_flonum2(Type *ty);
void push_struct(Type *ty);
int push_args(Node *node);
void copy_ret_buffer(Obj *var);
void copy_struct_reg(void);
void copy_struct_mem(void);
void cg_builtin_alloca(void);
void gen_expr(Node *node);
void gen_stmt(Node *node);
void assign_lvar_offsets(Obj *prog);
void emit_data(Obj *prog);
void emit_text(Obj *prog);
void store_fp(int r, int offset, int sz);
void store_gp(int r, int offset, int sz);
void emit_zero_bytes(int size, int offset_reg_is_rbp, int offset);
void emit_copy_from_rax_to_rdi(int size);

#endif // MCC_BACKEND_CODEGEN_INTERNAL_H
