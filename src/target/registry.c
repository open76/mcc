#include <mcc/target.h>

static MccTarget *targets;
static int target_count;
static const MccTarget *default_target;

static void register_target(MccTarget target) {
  targets = realloc(targets, sizeof(MccTarget) * (target_count + 1));
  targets[target_count] = target;
  if (target.is_default || !default_target)
    default_target = &targets[target_count];
  target_count++;
}

void mcc_register_builtin_targets(void) {
  if (target_count)
    return;

  register_target((MccTarget){
    .name = "x86_64_sysv",
    .triple = "x86_64-pc-linux-gnu",
    .arch = "x86_64",
    .vendor = "pc",
    .system = "linux",
    .abi = "sysv",
    .pointer_size = 8,
    .stack_align = 16,
    .is_default = true,
  });
}

const MccTarget *mcc_default_target(void) {
  mcc_register_builtin_targets();
  return default_target;
}

const MccTarget *mcc_find_target(char *name) {
  mcc_register_builtin_targets();
  for (int i = 0; i < target_count; i++)
    if (!strcmp(targets[i].name, name) || !strcmp(targets[i].triple, name))
      return &targets[i];
  return NULL;
}

void mcc_print_targets(FILE *out) {
  mcc_register_builtin_targets();
  for (int i = 0; i < target_count; i++)
    fprintf(out, "%s\t%s\n", targets[i].name, targets[i].triple);
}
