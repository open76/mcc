#include "diagnostics_internal.h"

char *mcc_diag_vformat(char *fmt, va_list ap) {
  va_list ap2;
  va_copy(ap2, ap);
  int len = vsnprintf(NULL, 0, fmt, ap2);
  va_end(ap2);

  if (len < 0)
    return strdup("failed to format diagnostic");

  char *buf = calloc(1, len + 1);
  vsnprintf(buf, len + 1, fmt, ap);
  return buf;
}
