#include <mcc/driver.h>
#include <mcc/target.h>

#define MCC_VERSION "1.0.0"

static const char *program_name(char *argv0) {
  if (!argv0 || !*argv0)
    return "mcc";
  char *slash = strrchr(argv0, '/');
  return slash ? slash + 1 : argv0;
}

void mcc_cli_print_version(FILE *out) {
  fprintf(out, "MCC %s\n", MCC_VERSION);
  fprintf(out, "Modern C Compiler for x86_64 SysV Linux\n");
  const MccTarget *target = mcc_default_target();
  fprintf(out, "Target: %s (%s)\n", target->name, target->triple);
}

void mcc_cli_print_help(FILE *out, char *argv0) {
  const char *prog = program_name(argv0);

  fprintf(out, "MCC %s - Modern C Compiler\n\n", MCC_VERSION);
  fprintf(out, "Usage:\n");
  fprintf(out, "  %s [options] file...\n\n", prog);

  fprintf(out, "Actions:\n");
  fprintf(out, "  -E                      preprocess only\n");
  fprintf(out, "  -S                      compile to assembly\n");
  fprintf(out, "  -c                      compile and assemble, but do not link\n");
  fprintf(out, "  -o <file>               write output to <file>\n");
  fprintf(out, "  -###                    print subprocess commands without hiding them\n\n");

  fprintf(out, "Preprocessor:\n");
  fprintf(out, "  -I <dir>, -I<dir>       add include directory\n");
  fprintf(out, "  -D <name>[=value]       define a preprocessor macro\n");
  fprintf(out, "  -U <name>               undefine a preprocessor macro\n");
  fprintf(out, "  -include <file>         include a file before the main input\n");
  fprintf(out, "  -M, -MD, -MMD           emit Makefile dependencies\n");
  fprintf(out, "  -MF <file>              dependency output file\n");
  fprintf(out, "  -MT <target>            dependency target name\n");
  fprintf(out, "  -MP                     add phony dependency targets\n\n");

  fprintf(out, "Language and diagnostics:\n");
  fprintf(out, "  -std=c11|c17|c23        select language mode (accepted; C11 core today)\n");
  fprintf(out, "  -Wall, -Wextra          enable common warning groups\n");
  fprintf(out, "  -Werror, -Wno-error     promote/demote warnings to errors\n");
  fprintf(out, "  -W<name>, -Wno-<name>   enable/disable a warning group\n");
  fprintf(out, "  -w                      disable warnings\n");
  fprintf(out, "  -pedantic               accept strict C diagnostic mode flag\n\n");

  fprintf(out, "Linking:\n");
  fprintf(out, "  -L <dir>, -L<dir>       add library search path\n");
  fprintf(out, "  -l <name>, -l<name>     link library\n");
  fprintf(out, "  -Wl,<arg>[,<arg>...]    pass arguments to the linker\n");
  fprintf(out, "  -Xlinker <arg>          pass one argument to the linker\n");
  fprintf(out, "  -static                 link a static executable\n");
  fprintf(out, "  -shared                 link a shared object\n  --resource-dir <dir>     use MCC headers/runtime from <dir>\n\n");

  fprintf(out, "Code generation:\n");
  fprintf(out, "  -O0/-O1/-O2             accepted optimization levels\n");
  fprintf(out, "  -g                      preserve debug flag for build compatibility\n");
  fprintf(out, "  -fcommon/-fno-common    control tentative definition emission\n");
  fprintf(out, "  -fPIC/-fpic             emit position-independent code where supported\n");
  fprintf(out, "  -fno-*                  accept common GCC-compatible negative feature flags\n\n");

  fprintf(out, "Targets:\n");
  fprintf(out, "  --print-targets          list registered compilation targets\n");
  fprintf(out, "  -target <name>           select a registered target (x86_64_sysv today)\n\n");

  fprintf(out, "Other:\n");
  fprintf(out, "  --help, -h              show this help\n");
  fprintf(out, "  --version, -v           show version information\n");
}

bool mcc_cli_is_help(char *arg) {
  return !strcmp(arg, "--help") || !strcmp(arg, "-h");
}

bool mcc_cli_is_version(char *arg) {
  return !strcmp(arg, "--version") || !strcmp(arg, "-v");
}

bool mcc_cli_is_print_targets(char *arg) {
  return !strcmp(arg, "--print-targets");
}

bool mcc_cli_option_needs_value(char *arg) {
  static char *opts[] = {
    "-o", "-I", "-D", "-U", "-L", "-l", "-idirafter", "-include",
    "-x", "-MF", "-MT", "-MQ", "-Xlinker", "-target", "--resource-dir",
  };

  for (int i = 0; i < sizeof(opts) / sizeof(*opts); i++)
    if (!strcmp(arg, opts[i]))
      return true;
  return false;
}

bool mcc_cli_is_warning_option(char *arg) {
  if (!strcmp(arg, "-w") || !strcmp(arg, "-W"))
    return true;
  if (!strncmp(arg, "-W", 2) && arg[2] != 'l' && arg[2] != '\0')
    return true;
  return false;
}

bool mcc_cli_is_codegen_option(char *arg) {
  if (!strncmp(arg, "-O", 2))
    return true;
  if (!strcmp(arg, "-g") || !strncmp(arg, "-g", 2))
    return true;
  if (!strcmp(arg, "-pg"))
    return true;
  if (!strcmp(arg, "-pipe"))
    return true;
  if (!strcmp(arg, "-pthread"))
    return true;
  if (!strcmp(arg, "-ansi") || !strcmp(arg, "-pedantic") || !strcmp(arg, "-pedantic-errors"))
    return true;
  if (!strncmp(arg, "-std=", 5))
    return true;
  if (!strncmp(arg, "-f", 2))
    return true;
  if (!strncmp(arg, "-m", 2))
    return true;
  return false;
}

bool mcc_cli_is_accepted_noop(char *arg) {
  return mcc_cli_is_warning_option(arg) || mcc_cli_is_codegen_option(arg);
}

noreturn void mcc_cli_missing_argument(char *arg) {
  error("%s: option requires an argument", arg);
}

noreturn void mcc_cli_unknown_argument(char *arg) {
  error("unknown argument: %s; try --help", arg);
}
