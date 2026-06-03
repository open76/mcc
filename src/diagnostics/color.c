#include "diagnostics_internal.h"

bool mcc_diag_color_enabled(void) {
  static bool initialized;
  static bool enabled;

  if (!initialized) {
    initialized = true;
    char *env = getenv("MCC_COLOR_DIAGNOSTICS");
    if (env && (!strcmp(env, "always") || !strcmp(env, "1")))
      enabled = true;
    else if (env && (!strcmp(env, "never") || !strcmp(env, "0")))
      enabled = false;
    else
      enabled = isatty(STDERR_FILENO);
  }

  return enabled;
}

char *mcc_diag_color(DiagnosticKind kind) {
  if (!mcc_diag_color_enabled())
    return "";

  switch (kind) {
  case DIAG_ERROR:
    return "\x1b[1;31m";
  case DIAG_WARNING:
    return "\x1b[1;35m";
  case DIAG_NOTE:
    return "\x1b[1;36m";
  }

  return "";
}

char *mcc_diag_reset(void) {
  return mcc_diag_color_enabled() ? "\x1b[0m" : "";
}

char *mcc_diag_kind_name(DiagnosticKind kind) {
  switch (kind) {
  case DIAG_ERROR:
    return "error";
  case DIAG_WARNING:
    return "warning";
  case DIAG_NOTE:
    return "note";
  }

  return "diagnostic";
}
