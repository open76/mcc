#ifndef MCC_TARGET_H
#define MCC_TARGET_H

#include <mcc/common.h>

typedef struct MccTarget MccTarget;
struct MccTarget {
  char *name;
  char *triple;
  char *arch;
  char *vendor;
  char *system;
  char *abi;
  int pointer_size;
  int stack_align;
  bool is_default;
};

void mcc_register_builtin_targets(void);
const MccTarget *mcc_default_target(void);
const MccTarget *mcc_find_target(char *name);
const MccTarget *mcc_linux_host_target(void);
void mcc_print_targets(FILE *out);

#endif // MCC_TARGET_H
