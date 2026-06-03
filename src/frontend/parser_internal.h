#ifndef MCC_FRONTEND_PARSER_INTERNAL_H
#define MCC_FRONTEND_PARSER_INTERNAL_H

#include <mcc/common.h>
#include <mcc/builtins.h>

typedef struct {
  Obj *var;
  Type *type_def;
  Type *enum_ty;
  int enum_val;
} VarScope;

typedef struct Scope Scope;
struct Scope {
  Scope *next;
  HashMap vars;
  HashMap tags;
};

typedef struct {
  bool is_typedef;
  bool is_static;
  bool is_extern;
  bool is_inline;
  bool is_tls;
  bool is_maybe_unused;
  bool is_nodiscard;
  int align;
} VarAttr;

typedef struct Initializer Initializer;
struct Initializer {
  Initializer *next;
  Type *ty;
  Token *tok;
  bool is_flexible;
  Node *expr;
  Initializer **children;
  Member *mem;
};

typedef struct InitDesg InitDesg;
struct InitDesg {
  InitDesg *next;
  int idx;
  Member *member;
  Obj *var;
};

extern Obj *locals;
extern Obj *globals;
extern Scope *scope;
extern Obj *current_fn;
extern Node *gotos;
extern Node *labels;
extern char *brk_label;
extern char *cont_label;
extern Node *current_switch;

int align_down(int n, int align);
void enter_scope(void);
void leave_scope(void);
VarScope *find_var(Token *tok);
Type *find_tag(Token *tok);
Node *new_node(NodeKind kind, Token *tok);
Node *new_binary(NodeKind kind, Node *lhs, Node *rhs, Token *tok);
Node *new_unary(NodeKind kind, Node *expr, Token *tok);
Node *new_num(int64_t val, Token *tok);
Node *new_long(int64_t val, Token *tok);
Node *new_ulong(long val, Token *tok);
Node *new_var_node(Obj *var, Token *tok);
Node *new_vla_ptr(Obj *var, Token *tok);
Node *new_cast(Node *expr, Type *ty);
VarScope *push_scope(char *name);
Initializer *new_initializer(Type *ty, bool is_flexible);
Obj *new_var(char *name, Type *ty);
Obj *new_lvar(char *name, Type *ty);
Obj *new_gvar(char *name, Type *ty);
char *new_unique_name(void);
Obj *new_anon_gvar(Type *ty);
Obj *new_string_literal(char *p, Type *ty);
char *get_ident(Token *tok);
Type *find_typedef(Token *tok);
void push_tag_scope(Token *tok, Type *ty);

bool is_typename(Token *tok);
Token *attribute_specifier_sequence(Token *tok, VarAttr *attr);
Token *gnu_attribute_sequence(Token *tok, VarAttr *attr, Type *ty);
Token *static_assert_declaration(Token *tok);
Type *declspec(Token **rest, Token *tok, VarAttr *attr);
Type *typename(Token **rest, Token *tok);
Type *enum_specifier(Token **rest, Token *tok);
Type *typeof_specifier(Token **rest, Token *tok);
Type *type_suffix(Token **rest, Token *tok, Type *ty);
Type *declarator(Token **rest, Token *tok, Type *ty);
Node *declaration(Token **rest, Token *tok, Type *basety, VarAttr *attr);
void array_initializer2(Token **rest, Token *tok, Initializer *init, int i);
void struct_initializer2(Token **rest, Token *tok, Initializer *init, Member *mem);
void initializer2(Token **rest, Token *tok, Initializer *init);
Initializer *initializer(Token **rest, Token *tok, Type *ty, Type **new_ty);
Node *lvar_initializer(Token **rest, Token *tok, Obj *var);
void gvar_initializer(Token **rest, Token *tok, Obj *var);
Node *compound_stmt(Token **rest, Token *tok);
Node *stmt(Token **rest, Token *tok);
Node *expr_stmt(Token **rest, Token *tok);
Node *expr(Token **rest, Token *tok);
int64_t eval(Node *node);
int64_t eval2(Node *node, char ***label);
int64_t eval_rval(Node *node, char ***label);
bool is_const_expr(Node *node);
Node *to_assign(Node *binary);
Node *assign(Token **rest, Token *tok);
Node *logor(Token **rest, Token *tok);
double eval_double(Node *node);
Node *conditional(Token **rest, Token *tok);
Node *logand(Token **rest, Token *tok);
Node *bitor(Token **rest, Token *tok);
Node *bitxor(Token **rest, Token *tok);
Node *bitand(Token **rest, Token *tok);
Node *equality(Token **rest, Token *tok);
Node *relational(Token **rest, Token *tok);
Node *shift(Token **rest, Token *tok);
Node *add(Token **rest, Token *tok);
Node *new_add(Node *lhs, Node *rhs, Token *tok);
Node *new_sub(Node *lhs, Node *rhs, Token *tok);
Node *mul(Token **rest, Token *tok);
Node *cast(Token **rest, Token *tok);
Member *get_struct_member(Type *ty, Token *tok);
Type *struct_decl(Token **rest, Token *tok);
Type *union_decl(Token **rest, Token *tok);
Node *postfix(Token **rest, Token *tok);
Node *funcall(Token **rest, Token *tok, Node *node);
Node *unary(Token **rest, Token *tok);
Node *primary(Token **rest, Token *tok);
Token *parse_typedef(Token *tok, Type *basety);
bool is_function(Token *tok);
Token *function(Token *tok, Type *basety, VarAttr *attr);
Token *global_variable(Token *tok, Type *basety, VarAttr *attr);

Token *skip_excess_element(Token *tok);
void string_initializer(Token **rest, Token *tok, Initializer *init);
void array_designator(Token **rest, Token *tok, Type *ty, int *begin, int *end);
Member *struct_designator(Token **rest, Token *tok, Type *ty);
void designation(Token **rest, Token *tok, Initializer *init);
int count_array_init_elements(Token *tok, Type *ty);
void array_initializer1(Token **rest, Token *tok, Initializer *init);
void struct_initializer1(Token **rest, Token *tok, Initializer *init);
void union_initializer(Token **rest, Token *tok, Initializer *init);
Type *copy_struct_type(Type *ty);
Node *init_desg_expr(InitDesg *desg, Token *tok);
Node *create_lvar_init(Initializer *init, Type *ty, InitDesg *desg, Token *tok);
uint64_t read_buf(char *buf, int sz);
void write_buf(char *buf, uint64_t val, int sz);
Relocation *write_gvar_data(Relocation *cur, Initializer *init, Type *ty, char *buf, int offset);
Node *asm_stmt(Token **rest, Token *tok);
void create_param_lvars(Type *param);
void resolve_goto_labels(void);
Obj *find_func(char *name);
void mark_live(Obj *var);
void scan_globals(void);
void warn_unused_locals(Obj *fn);
void warn_missing_return(Obj *fn);
Type *func_params(Token **rest, Token *tok, Type *ty);
Type *array_dimensions(Token **rest, Token *tok, Type *ty);
Type *pointers(Token **rest, Token *tok, Type *ty);
Type *abstract_declarator(Token **rest, Token *tok, Type *ty);
bool is_end(Token *tok);
bool consume_end(Token **rest, Token *tok);
Node *compute_vla_size(Type *ty, Token *tok);
Node *new_alloca(Node *sz);
void struct_members(Token **rest, Token *tok, Type *ty);
Token *attribute_list(Token *tok, Type *ty);
Type *struct_union_decl(Token **rest, Token *tok);
Node *struct_ref(Node *node, Token *tok);
Node *new_inc_dec(Node *node, Token *tok, int addend);
Node *generic_selection(Token **rest, Token *tok);

#endif
