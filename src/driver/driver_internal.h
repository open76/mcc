#ifndef MCC_DRIVER_INTERNAL_H
#define MCC_DRIVER_INTERNAL_H

#include <mcc/driver.h>

typedef enum {
  FILE_NONE, FILE_C, FILE_ASM, FILE_OBJ, FILE_AR, FILE_DSO,
} FileType;

extern StringArray include_paths;
extern bool opt_fcommon;
extern bool opt_fpic;
extern bool opt_debug;
extern int opt_optimize;
extern FileType opt_x;
extern StringArray opt_include;
extern bool opt_E;
extern bool opt_M;
extern bool opt_MD;
extern bool opt_MMD;
extern bool opt_MP;
extern bool opt_S;
extern bool opt_c;
extern bool opt_cc1;
extern bool opt_hash_hash_hash;
extern bool opt_static;
extern bool opt_shared;
extern bool opt_pthread;
extern char *opt_MF;
extern char *opt_MT;
extern char *opt_o;
extern StringArray ld_extra_args;
extern StringArray std_include_paths;
extern char *driver_dir;
extern char *resource_dir;
extern char *base_file;
extern char *driver_output_file;
extern StringArray input_paths;
extern StringArray tmpfiles;

void add_default_include_paths(char *argv0);
void parse_args(int argc, char **argv);
FILE *open_file(char *path);
bool endswith(char *p, char *q);
char *replace_extn(char *tmpl, char *extn);
void cleanup(void);
char *create_tmpfile(void);
void run_subprocess(char **argv);
void run_cc1(int argc, char **argv, char *input, char *output);
void assemble(char *input, char *output);
void run_linker(StringArray *inputs, char *output);
void cc1(void);
char *quote_makefile(char *s);
char *find_libpath(void);
char *find_gcc_libpath(void);
char *find_resource_dir(void);
char *find_runtime_library(bool shared);
FileType get_file_type(char *filename);

#endif // MCC_DRIVER_INTERNAL_H
