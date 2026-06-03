#include <mcc/target.h>

// Linux target policy lives here instead of being scattered through the driver.
// The current backend is x86_64 SysV only, but linker and include defaults now
// have a single target-owned description to grow from.
const MccTarget *mcc_linux_host_target(void) {
  const MccTarget *target = mcc_find_target("x86_64_sysv");
  if (!target)
    error("internal error: default Linux target is not registered");
  return target;
}
