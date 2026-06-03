#include "driver_internal.h"

StringArray include_paths;
bool opt_fcommon = true;
bool opt_fpic;
bool opt_debug;
int opt_optimize;

FileType opt_x;
StringArray opt_include;
bool opt_E;
bool opt_M;
bool opt_MD;
bool opt_MMD;
bool opt_MP;
bool opt_S;
bool opt_c;
bool opt_cc1;
bool opt_hash_hash_hash;
bool opt_static;
bool opt_shared;
bool opt_pthread;
char *opt_MF;
char *opt_MT;
char *opt_o;

StringArray ld_extra_args;
StringArray std_include_paths;
char *driver_dir;
char *resource_dir;

char *base_file;
char *driver_output_file;

StringArray input_paths;
StringArray tmpfiles;
