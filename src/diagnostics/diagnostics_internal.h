#ifndef MCC_DIAGNOSTICS_INTERNAL_H
#define MCC_DIAGNOSTICS_INTERNAL_H

#include <mcc/common.h>

typedef enum {
  DIAG_ERROR,
  DIAG_WARNING,
  DIAG_NOTE,
} DiagnosticKind;

typedef struct {
  DiagnosticKind kind;
  char *option;
  bool promoted;
  File *file;
  int line_no;
  char *loc;
  int len;
  Token *origin;
  char *message;
} Diagnostic;

bool mcc_diag_color_enabled(void);
char *mcc_diag_kind_name(DiagnosticKind kind);
char *mcc_diag_color(DiagnosticKind kind);
char *mcc_diag_reset(void);
char *mcc_diag_vformat(char *fmt, va_list ap);
void mcc_diag_render(Diagnostic *diag);
File *mcc_diag_current_file(void);
void mcc_diag_source_line(File *file, char *loc, char **line, char **end, int *line_no);
int mcc_diag_column(char *line, char *loc);

bool mcc_warning_global_enabled(void);
bool mcc_warning_as_error(void);
void mcc_warning_set_global(bool enabled);
void mcc_warning_set_werror(bool enabled);
void mcc_warning_enable(char *name);
void mcc_warning_disable(char *name);
bool mcc_warning_enabled(char *name);

#endif
