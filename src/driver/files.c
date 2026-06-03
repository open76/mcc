#include "driver_internal.h"

FILE *open_file(char *path) {
  if (!path || strcmp(path, "-") == 0)
    return stdout;

  FILE *out = fopen(path, "w");
  if (!out)
    error("cannot open output file: %s: %s", path, strerror(errno));
  return out;
}

bool endswith(char *p, char *q) {
  int len1 = strlen(p);
  int len2 = strlen(q);
  return (len1 >= len2) && !strcmp(p + len1 - len2, q);
}

// Replace file extension
char *replace_extn(char *tmpl, char *extn) {
  char *filename = basename(strdup(tmpl));
  char *dot = strrchr(filename, '.');
  if (dot)
    *dot = '\0';
  return format("%s%s", filename, extn);
}

void cleanup(void) {
  for (int i = 0; i < tmpfiles.len; i++)
    unlink(tmpfiles.data[i]);
}

char *create_tmpfile(void) {
  char *path = strdup("/tmp/mcc-XXXXXX");
  int fd = mkstemp(path);
  if (fd == -1)
    error("mkstemp failed: %s", strerror(errno));
  close(fd);

  strarray_push(&tmpfiles, path);
  return path;
}
char *find_file(char *pattern) {
  char *path = NULL;
  glob_t buf = {};
  glob(pattern, 0, NULL, &buf);
  if (buf.gl_pathc > 0)
    path = strdup(buf.gl_pathv[buf.gl_pathc - 1]);
  globfree(&buf);
  return path;
}

// Returns true if a given file exists.
bool file_exists(char *path) {
  struct stat st;
  return !stat(path, &st);
}

char *find_libpath(void) {
  if (file_exists("/usr/lib/x86_64-linux-gnu/crti.o"))
    return "/usr/lib/x86_64-linux-gnu";
  if (file_exists("/usr/lib64/crti.o"))
    return "/usr/lib64";
  error("library path is not found");
}

char *find_gcc_libpath(void) {
  char *paths[] = {
    "/usr/lib/gcc/x86_64-linux-gnu/*/crtbegin.o",
    "/usr/lib/gcc/x86_64-pc-linux-gnu/*/crtbegin.o", // For Gentoo
    "/usr/lib/gcc/x86_64-redhat-linux/*/crtbegin.o", // For Fedora
  };

  for (int i = 0; i < sizeof(paths) / sizeof(*paths); i++) {
    char *path = find_file(paths[i]);
    if (path)
      return dirname(path);
  }

  error("gcc library path is not found");
}
FileType get_file_type(char *filename) {
  if (opt_x != FILE_NONE)
    return opt_x;

  if (endswith(filename, ".a"))
    return FILE_AR;
  if (endswith(filename, ".so"))
    return FILE_DSO;
  if (endswith(filename, ".o"))
    return FILE_OBJ;
  if (endswith(filename, ".c"))
    return FILE_C;
  if (endswith(filename, ".s"))
    return FILE_ASM;

  error("<command line>: unknown file extension: %s", filename);
}

static char *parent_dir(char *path) {
  return dirname(strdup(path));
}

char *find_resource_dir(void) {
  if (resource_dir && file_exists(resource_dir))
    return resource_dir;

  char *env = getenv("MCC_RESOURCE_DIR");
  if (env && *env && file_exists(env))
    return env;

  if (driver_dir) {
    char *candidate = format("%s/lib/include", driver_dir);
    if (file_exists(candidate))
      return driver_dir;

    candidate = format("%s/../lib/x86_64-linux-mcc", driver_dir);
    if (file_exists(candidate))
      return candidate;

    char *prefix = parent_dir(driver_dir);
    candidate = format("%s/lib/x86_64-linux-mcc", prefix);
    if (file_exists(candidate))
      return candidate;
  }

  if (file_exists("./lib/include") || file_exists("./libmcc.a") || file_exists("./libmcc.so"))
    return ".";

  if (file_exists("/usr/lib/x86_64-linux-mcc"))
    return "/usr/lib/x86_64-linux-mcc";

  if (file_exists("/usr/local/lib/x86_64-linux-mcc"))
    return "/usr/local/lib/x86_64-linux-mcc";

  return NULL;
}

char *find_runtime_library(bool shared) {
  char *res = find_resource_dir();
  char *name = shared ? "libmcc.so" : "libmcc.a";

  if (res) {
    char *path = format("%s/%s", res, name);
    if (file_exists(path))
      return path;
    path = format("%s/runtime/%s", res, name);
    if (file_exists(path))
      return path;
  }

  if (file_exists(name))
    return name;

  char *system = format("/usr/lib/x86_64-linux-mcc/%s", name);
  if (file_exists(system))
    return system;

  char *local = format("/usr/local/lib/x86_64-linux-mcc/%s", name);
  if (file_exists(local))
    return local;

  return NULL;
}
