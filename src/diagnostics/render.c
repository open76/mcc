#include "diagnostics_internal.h"

static void print_margin(int width) {
  fprintf(stderr, " %*s | ", width, "");
}

static int decimal_width(int n) {
  int w = 1;
  while (n >= 10) {
    n /= 10;
    w++;
  }
  return w;
}

static void render_source(Diagnostic *diag, char *line, char *end) {
  int width = decimal_width(diag->line_no);
  int col = mcc_diag_column(line, diag->loc);

  fprintf(stderr, " %*d | %.*s\n", width, diag->line_no, (int)(end - line), line);
  print_margin(width);

  int spaces = display_width(line, diag->loc - line);
  fprintf(stderr, "%*s%s^", spaces, "", mcc_diag_color(diag->kind));
  int carets = diag->len > 1 ? diag->len - 1 : 0;
  for (int i = 0; i < carets && diag->loc + i + 1 < end; i++)
    fputc('~', stderr);
  fprintf(stderr, "%s %s\n", mcc_diag_reset(), diag->message);

  fprintf(stderr, " %*s = %s:%d:%d\n", width, "", diag->file->display_name, diag->line_no, col);
}

void mcc_diag_render(Diagnostic *diag) {
  char *line;
  char *end;
  int line_no;
  mcc_diag_source_line(diag->file, diag->loc, &line, &end, &line_no);
  diag->line_no = line_no;

  char *kind = mcc_diag_kind_name(diag->kind);
  fprintf(stderr, "%s:%d:%d: %s%s%s", diag->file->display_name, diag->line_no,
          mcc_diag_column(line, diag->loc), mcc_diag_color(diag->kind), kind, mcc_diag_reset());

  if (diag->option)
    fprintf(stderr, " [%s]", diag->option);
  if (diag->promoted)
    fprintf(stderr, " treated as error");
  fprintf(stderr, "\n");

  render_source(diag, line, end);
}
