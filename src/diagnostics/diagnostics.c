#include "diagnostics_internal.h"

static void emit_diagnostic(DiagnosticKind kind, Token *tok, char *option, bool promoted,
                            char *fmt, va_list ap) {
  File *file = tok ? tok->file : mcc_diag_current_file();
  char *loc = tok ? tok->loc : file->contents;

  Diagnostic diag = {
    .kind = kind,
    .option = option,
    .promoted = promoted,
    .file = file,
    .loc = loc,
    .len = tok ? tok->len : 1,
    .origin = tok ? tok->origin : NULL,
    .message = mcc_diag_vformat(fmt, ap),
  };

  mcc_diag_render(&diag);
  if (diag.origin && diag.origin != tok) {
    va_list empty;
    memset(&empty, 0, sizeof(empty));
    Diagnostic note = {
      .kind = DIAG_NOTE,
      .file = diag.origin->file,
      .loc = diag.origin->loc,
      .len = diag.origin->len,
      .message = "expanded from this macro use",
    };
    mcc_diag_render(&note);
  }
  free(diag.message);
}

noreturn void error(char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);
  fprintf(stderr, "\n");
  va_end(ap);
  exit(1);
}

noreturn void error_at(char *loc, char *fmt, ...) {
  File *file = mcc_diag_current_file();
  if (!file)
    error("diagnostic without source file");

  Token tok = {.file = file, .loc = loc};
  va_list ap;
  va_start(ap, fmt);
  emit_diagnostic(DIAG_ERROR, &tok, NULL, false, fmt, ap);
  va_end(ap);
  exit(1);
}

noreturn void error_tok(Token *tok, char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  emit_diagnostic(DIAG_ERROR, tok, NULL, false, fmt, ap);
  va_end(ap);
  exit(1);
}

void warn_tok(Token *tok, char *fmt, ...) {
  if (!mcc_warning_global_enabled())
    return;

  va_list ap;
  va_start(ap, fmt);
  emit_diagnostic(mcc_warning_as_error() ? DIAG_ERROR : DIAG_WARNING, tok, NULL,
                  mcc_warning_as_error(), fmt, ap);
  va_end(ap);

  if (mcc_warning_as_error())
    exit(1);
}

void note_tok(Token *tok, char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  emit_diagnostic(DIAG_NOTE, tok, NULL, false, fmt, ap);
  va_end(ap);
}

void mcc_diagnostics_set_warnings(bool enabled) {
  mcc_warning_set_global(enabled);
}

void mcc_diagnostics_set_werror(bool enabled) {
  mcc_warning_set_werror(enabled);
}

void mcc_diagnostics_enable_warning(char *name) {
  mcc_warning_enable(name);
}

void mcc_diagnostics_disable_warning(char *name) {
  mcc_warning_disable(name);
}

bool mcc_diagnostics_warning_enabled(char *name) {
  return mcc_warning_enabled(name);
}
