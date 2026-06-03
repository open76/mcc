#include "driver_internal.h"
#include <mcc/target.h>

void add_default_include_paths(char *argv0) {
  (void)argv0;
  char *res = find_resource_dir();

  // MCC's freestanding headers must be available even when the driver is
  // installed as /usr/bin/mcc.  Prefer an explicit resource directory, then
  // the development tree, then the system toolchain resource directory.
  if (res) {
    char *inc = format("%s/include", res);
    if (file_exists(inc))
      strarray_push(&include_paths, inc);

    inc = format("%s/lib/include", res);
    if (file_exists(inc))
      strarray_push(&include_paths, inc);
  }

  if (file_exists("/usr/lib/x86_64-linux-mcc/include"))
    strarray_push(&include_paths, "/usr/lib/x86_64-linux-mcc/include");
  if (file_exists("/usr/local/lib/x86_64-linux-mcc/include"))
    strarray_push(&include_paths, "/usr/local/lib/x86_64-linux-mcc/include");

  // GCC's internal include directory is a useful fallback for builtin C
  // headers such as <stddef.h> when MCC is run from an uninstalled build.
  char *gcc_inc = format("%s/include", find_gcc_libpath());
  if (file_exists(gcc_inc))
    strarray_push(&include_paths, gcc_inc);

  // Add standard include paths after MCC's compiler headers so <stddef.h>,
  // <stdarg.h>, etc. resolve to the MCC versions required by glibc headers.
  strarray_push(&include_paths, "/usr/local/include");
  strarray_push(&include_paths, "/usr/include/x86_64-linux-gnu");
  strarray_push(&include_paths, "/usr/include");

  // Keep a copy of the standard include paths for -MMD option.
  for (int i = 0; i < include_paths.len; i++)
    strarray_push(&std_include_paths, include_paths.data[i]);
}

static void define(char *str) {
  char *eq = strchr(str, '=');
  if (eq)
    define_macro(strndup(str, eq - str), eq + 1);
  else
    define_macro(str, "1");
}

static FileType parse_opt_x(char *s) {
  if (!strcmp(s, "c"))
    return FILE_C;
  if (!strcmp(s, "assembler"))
    return FILE_ASM;
  if (!strcmp(s, "none"))
    return FILE_NONE;
  error("<command line>: unknown argument for -x: %s", s);
}


static void parse_warning_option(char *arg) {
  if (!strcmp(arg, "-w")) {
    mcc_diagnostics_set_warnings(false);
    return;
  }

  if (!strcmp(arg, "-Wall")) {
    mcc_diagnostics_enable_warning("all");
    return;
  }

  if (!strcmp(arg, "-Wextra")) {
    mcc_diagnostics_enable_warning("extra");
    return;
  }

  if (!strcmp(arg, "-Werror")) {
    mcc_diagnostics_set_werror(true);
    return;
  }

  if (!strcmp(arg, "-Wno-error")) {
    mcc_diagnostics_set_werror(false);
    return;
  }

  if (!strncmp(arg, "-Wno-", 5)) {
    mcc_diagnostics_disable_warning(arg + 5);
    return;
  }

  if (!strncmp(arg, "-W", 2)) {
    mcc_diagnostics_enable_warning(arg + 2);
    return;
  }
}

static void accept_codegen_option(char *arg) {
  if (!strcmp(arg, "-pthread")) {
    opt_pthread = true;
    define_macro("_REENTRANT", "1");
    return;
  }

  if (!strncmp(arg, "-std=", 5)) {
    char *std = arg + 5;
    if (strcmp(std, "c11") && strcmp(std, "gnu11") &&
        strcmp(std, "c17") && strcmp(std, "gnu17") &&
        strcmp(std, "c23") && strcmp(std, "gnu23") &&
        strcmp(std, "c2x") && strcmp(std, "gnu2x"))
      error("unsupported language standard: %s", std);
    return;
  }

  if (!strcmp(arg, "-ansi"))
    return;

  if (!strncmp(arg, "-O", 2)) {
    if (strcmp(arg, "-O") && strcmp(arg, "-O0") && strcmp(arg, "-O1") &&
        strcmp(arg, "-O2") && strcmp(arg, "-O3") && strcmp(arg, "-Os") &&
        strcmp(arg, "-Og"))
      error("unsupported optimization level: %s", arg);
    return;
  }

  if (!strcmp(arg, "-fcommon") || !strcmp(arg, "-fno-common") ||
      !strcmp(arg, "-fpic") || !strcmp(arg, "-fPIC"))
    return;

  // GCC-compatible feature flags that do not change MCC output yet.
  if (!strncmp(arg, "-f", 2) || !strncmp(arg, "-m", 2) ||
      !strcmp(arg, "-g") || !strncmp(arg, "-g", 2) ||
      !strcmp(arg, "-pg") || !strcmp(arg, "-pipe"))
    return;

  mcc_cli_unknown_argument(arg);
}

char *quote_makefile(char *s) {
  char *buf = calloc(1, strlen(s) * 2 + 1);

  for (int i = 0, j = 0; s[i]; i++) {
    switch (s[i]) {
    case '$':
      buf[j++] = '$';
      buf[j++] = '$';
      break;
    case '#':
      buf[j++] = '\\';
      buf[j++] = '#';
      break;
    case ' ':
    case '\t':
      for (int k = i - 1; k >= 0 && s[k] == '\\'; k--)
        buf[j++] = '\\';
      buf[j++] = '\\';
      buf[j++] = s[i];
      break;
    default:
      buf[j++] = s[i];
      break;
    }
  }
  return buf;
}

void parse_args(int argc, char **argv) {
  // Make sure that all command line options that take an argument
  // have an argument.
  for (int i = 1; i < argc; i++)
    if (mcc_cli_option_needs_value(argv[i]))
      if (!argv[++i])
        mcc_cli_missing_argument(argv[i - 1]);

  StringArray idirafter = {};

  for (int i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "-###")) {
      opt_hash_hash_hash = true;
      continue;
    }

    if (!strcmp(argv[i], "-cc1")) {
      opt_cc1 = true;
      continue;
    }

    if (mcc_cli_is_help(argv[i])) {
      mcc_cli_print_help(stdout, argv[0]);
      exit(0);
    }

    if (mcc_cli_is_version(argv[i])) {
      mcc_cli_print_version(stdout);
      exit(0);
    }

    if (mcc_cli_is_print_targets(argv[i])) {
      mcc_print_targets(stdout);
      exit(0);
    }

    if (!strcmp(argv[i], "-target")) {
      if (!mcc_find_target(argv[++i]))
        error("unknown target: %s", argv[i]);
      continue;
    }

    if (!strcmp(argv[i], "--resource-dir")) {
      resource_dir = argv[++i];
      continue;
    }

    if (!strcmp(argv[i], "-o")) {
      opt_o = argv[++i];
      continue;
    }

    if (!strncmp(argv[i], "-o", 2)) {
      opt_o = argv[i] + 2;
      continue;
    }

    if (!strcmp(argv[i], "-S")) {
      opt_S = true;
      continue;
    }

    if (!strcmp(argv[i], "-fcommon")) {
      opt_fcommon = true;
      continue;
    }

    if (!strcmp(argv[i], "-fno-common")) {
      opt_fcommon = false;
      continue;
    }

    if (!strcmp(argv[i], "-g") || !strncmp(argv[i], "-g", 2)) {
      opt_debug = true;
      continue;
    }

    if (!strncmp(argv[i], "-O", 2)) {
      if (!strcmp(argv[i], "-O") || !strcmp(argv[i], "-O1"))
        opt_optimize = 1;
      else if (!strcmp(argv[i], "-O0"))
        opt_optimize = 0;
      else if (!strcmp(argv[i], "-O2"))
        opt_optimize = 2;
      else if (!strcmp(argv[i], "-O3"))
        opt_optimize = 3;
      else if (!strcmp(argv[i], "-Os"))
        opt_optimize = 2;
      else if (!strcmp(argv[i], "-Og"))
        opt_optimize = 1;
      else
        error("unsupported optimization level: %s", argv[i]);
      continue;
    }

    if (!strcmp(argv[i], "-c")) {
      opt_c = true;
      continue;
    }

    if (!strcmp(argv[i], "-E")) {
      opt_E = true;
      continue;
    }

    if (!strcmp(argv[i], "-I")) {
      strarray_push(&include_paths, argv[++i]);
      continue;
    }

    if (!strncmp(argv[i], "-I", 2)) {
      strarray_push(&include_paths, argv[i] + 2);
      continue;
    }

    if (!strcmp(argv[i], "-D")) {
      define(argv[++i]);
      continue;
    }

    if (!strncmp(argv[i], "-D", 2)) {
      define(argv[i] + 2);
      continue;
    }

    if (!strcmp(argv[i], "-U")) {
      undef_macro(argv[++i]);
      continue;
    }

    if (!strncmp(argv[i], "-U", 2)) {
      undef_macro(argv[i] + 2);
      continue;
    }

    if (!strcmp(argv[i], "-include")) {
      strarray_push(&opt_include, argv[++i]);
      continue;
    }

    if (!strcmp(argv[i], "-x")) {
      opt_x = parse_opt_x(argv[++i]);
      continue;
    }

    if (!strncmp(argv[i], "-x", 2)) {
      opt_x = parse_opt_x(argv[i] + 2);
      continue;
    }

    if (!strcmp(argv[i], "-l")) {
      strarray_push(&input_paths, format("-l%s", argv[++i]));
      continue;
    }

    if (!strncmp(argv[i], "-l", 2) || !strncmp(argv[i], "-Wl,", 4)) {
      strarray_push(&input_paths, argv[i]);
      continue;
    }

    if (!strcmp(argv[i], "-Xlinker")) {
      strarray_push(&ld_extra_args, argv[++i]);
      continue;
    }

    if (!strcmp(argv[i], "-s")) {
      strarray_push(&ld_extra_args, "-s");
      continue;
    }

    if (!strcmp(argv[i], "-M")) {
      opt_M = true;
      continue;
    }

    if (!strcmp(argv[i], "-MF")) {
      opt_MF = argv[++i];
      continue;
    }

    if (!strcmp(argv[i], "-MP")) {
      opt_MP = true;
      continue;
    }

    if (!strcmp(argv[i], "-MT")) {
      if (opt_MT == NULL)
        opt_MT = argv[++i];
      else
        opt_MT = format("%s %s", opt_MT, argv[++i]);
      continue;
    }

    if (!strcmp(argv[i], "-MD")) {
      opt_MD = true;
      continue;
    }

    if (!strcmp(argv[i], "-MQ")) {
      if (opt_MT == NULL)
        opt_MT = quote_makefile(argv[++i]);
      else
        opt_MT = format("%s %s", opt_MT, quote_makefile(argv[++i]));
      continue;
    }

    if (!strcmp(argv[i], "-MMD")) {
      opt_MD = opt_MMD = true;
      continue;
    }

    if (!strcmp(argv[i], "-fpic") || !strcmp(argv[i], "-fPIC")) {
      opt_fpic = true;
      continue;
    }

    if (!strcmp(argv[i], "-cc1-input")) {
      base_file = argv[++i];
      continue;
    }

    if (!strcmp(argv[i], "-cc1-output")) {
      driver_output_file = argv[++i];
      continue;
    }

    if (!strcmp(argv[i], "-idirafter")) {
      strarray_push(&idirafter, argv[++i]);
      continue;
    }

    if (!strcmp(argv[i], "-isystem") || !strcmp(argv[i], "-iquote")) {
      strarray_push(&include_paths, argv[++i]);
      continue;
    }

    if (!strncmp(argv[i], "-isystem", 8)) {
      strarray_push(&include_paths, argv[i] + 8);
      continue;
    }

    if (!strncmp(argv[i], "-iquote", 7)) {
      strarray_push(&include_paths, argv[i] + 7);
      continue;
    }

    if (!strcmp(argv[i], "-static")) {
      opt_static = true;
      strarray_push(&ld_extra_args, "-static");
      continue;
    }

    if (!strcmp(argv[i], "-shared")) {
      opt_shared = true;
      strarray_push(&ld_extra_args, "-shared");
      continue;
    }

    if (!strcmp(argv[i], "-L")) {
      strarray_push(&ld_extra_args, "-L");
      strarray_push(&ld_extra_args, argv[++i]);
      continue;
    }

    if (!strncmp(argv[i], "-L", 2)) {
      strarray_push(&ld_extra_args, "-L");
      strarray_push(&ld_extra_args, argv[i] + 2);
      continue;
    }

    if (!strcmp(argv[i], "-hashmap-test")) {
      hashmap_test();
      exit(0);
    }

    if (mcc_cli_is_warning_option(argv[i])) {
      parse_warning_option(argv[i]);
      continue;
    }

    if (mcc_cli_is_codegen_option(argv[i])) {
      accept_codegen_option(argv[i]);
      continue;
    }

    if (argv[i][0] == '-' && argv[i][1] != '\0')
      mcc_cli_unknown_argument(argv[i]);

    strarray_push(&input_paths, argv[i]);
  }

  for (int i = 0; i < idirafter.len; i++)
    strarray_push(&include_paths, idirafter.data[i]);

  if (input_paths.len == 0)
    error("no input files");

  // -E implies that the input is the C macro language.
  if (opt_E)
    opt_x = FILE_C;
}
