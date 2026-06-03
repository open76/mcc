#include "diagnostics_internal.h"

typedef struct {
  char *name;
  bool enabled;
} WarningGroup;

static bool warnings_enabled = true;
static bool warnings_as_errors;
static WarningGroup groups[] = {
  {"unused", false},
  {"return-type", false},
  {"implicit-function-declaration", false},
};

static WarningGroup *find_group(char *name) {
  for (int i = 0; i < sizeof(groups) / sizeof(*groups); i++)
    if (!strcmp(groups[i].name, name))
      return &groups[i];
  return NULL;
}

static void set_group(char *name, bool enabled) {
  WarningGroup *group = find_group(name);
  if (group)
    group->enabled = enabled;
}

bool mcc_warning_global_enabled(void) {
  return warnings_enabled;
}

bool mcc_warning_as_error(void) {
  return warnings_as_errors;
}

void mcc_warning_set_global(bool enabled) {
  warnings_enabled = enabled;
}

void mcc_warning_set_werror(bool enabled) {
  warnings_as_errors = enabled;
}

void mcc_warning_enable(char *name) {
  if (!strcmp(name, "all")) {
    set_group("return-type", true);
    set_group("implicit-function-declaration", true);
    return;
  }

  if (!strcmp(name, "extra")) {
    set_group("unused", true);
    return;
  }

  set_group(name, true);
}

void mcc_warning_disable(char *name) {
  if (!strcmp(name, "all")) {
    for (int i = 0; i < sizeof(groups) / sizeof(*groups); i++)
      groups[i].enabled = false;
    return;
  }

  if (!strcmp(name, "extra")) {
    set_group("unused", false);
    return;
  }

  set_group(name, false);
}

bool mcc_warning_enabled(char *name) {
  if (!warnings_enabled)
    return false;

  WarningGroup *group = find_group(name);
  return group && group->enabled;
}
