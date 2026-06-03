#include "diagnostics_internal.h"

static File *current_diag_file;

void mcc_diagnostics_set_current_file(File *file) {
  current_diag_file = file;
}

File *mcc_diag_current_file(void) {
  return current_diag_file;
}

void mcc_diag_source_line(File *file, char *loc, char **line, char **end, int *line_no) {
  char *input = file->contents;
  char *p = loc;

  while (input < p && p[-1] != '\n')
    p--;

  char *q = loc;
  while (*q && *q != '\n')
    q++;

  int n = 1;
  for (char *s = input; s < loc; s++)
    if (*s == '\n')
      n++;

  *line = p;
  *end = q;
  *line_no = n;
}

int mcc_diag_column(char *line, char *loc) {
  return display_width(line, loc - line) + 1;
}
