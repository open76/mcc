#ifndef MCC_PP_INTERNAL_H
#define MCC_PP_INTERNAL_H

#include <mcc/common.h>

typedef struct MacroParam MacroParam;
struct MacroParam {
  MacroParam *next;
  char *name;
};

typedef struct MacroArg MacroArg;
struct MacroArg {
  MacroArg *next;
  char *name;
  bool is_va_args;
  Token *tok;
};

typedef Token *macro_handler_fn(Token *);

typedef struct Macro Macro;
struct Macro {
  char *name;
  bool is_objlike;
  MacroParam *params;
  char *va_args_name;
  Token *body;
  macro_handler_fn *handler;
};

typedef struct CondIncl CondIncl;
struct CondIncl {
  CondIncl *next;
  enum { IN_THEN, IN_ELIF, IN_ELSE } ctx;
  Token *tok;
  bool included;
};

typedef struct Hideset Hideset;
struct Hideset {
  Hideset *next;
  char *name;
};

typedef enum {
  STR_NONE,
  STR_UTF8,
  STR_UTF16,
  STR_UTF32,
  STR_WIDE,
} StringKind;

extern HashMap macros;
extern CondIncl *cond_incl;
extern HashMap pragma_once;
extern int include_next_idx;

bool pp_is_hash(Token *tok);
Token *pp_skip_line(Token *tok);
Token *pp_copy_token(Token *tok);
Token *pp_new_eof(Token *tok);
Token *pp_append(Token *tok1, Token *tok2);
Token *pp_copy_line(Token **rest, Token *tok);
Token *pp_new_num_token(int val, Token *tmpl);
Token *pp_new_str_token(char *str, Token *tmpl);
char *pp_join_tokens(Token *tok, Token *end);

Hideset *pp_new_hideset(char *name);
Hideset *pp_hideset_union(Hideset *hs1, Hideset *hs2);
bool pp_hideset_contains(Hideset *hs, char *s, int len);
Hideset *pp_hideset_intersection(Hideset *hs1, Hideset *hs2);
Token *pp_add_hideset(Token *tok, Hideset *hs);

Token *pp_skip_cond_incl(Token *tok);
CondIncl *pp_push_cond_incl(Token *tok, bool included);
long pp_eval_const_expr(Token **rest, Token *tok);

Macro *pp_find_macro(Token *tok);
Macro *pp_add_macro(char *name, bool is_objlike, Token *body);
void pp_read_macro_definition(Token **rest, Token *tok);
bool pp_expand_macro(Token **rest, Token *tok);

char *pp_search_include_next(char *filename);
char *pp_read_include_filename(Token **rest, Token *tok, bool *is_dquote);
Token *pp_include_file(Token *tok, char *path, Token *filename_tok);
void pp_read_line_marker(Token **rest, Token *tok);

void pp_init_predefined_macros(void);
void pp_join_adjacent_string_literals(Token *tok);
Token *pp_preprocess2(Token *tok);

#endif
