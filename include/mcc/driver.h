#ifndef MCC_DRIVER_H
#define MCC_DRIVER_H

#include <mcc/common.h>

int mcc_driver_main(int argc, char **argv);
void mcc_cli_print_version(FILE *out);
void mcc_cli_print_help(FILE *out, char *argv0);
bool mcc_cli_is_help(char *arg);
bool mcc_cli_is_version(char *arg);
bool mcc_cli_is_print_targets(char *arg);
bool mcc_cli_option_needs_value(char *arg);
bool mcc_cli_is_warning_option(char *arg);
bool mcc_cli_is_codegen_option(char *arg);
bool mcc_cli_is_accepted_noop(char *arg);
noreturn void mcc_cli_missing_argument(char *arg);
noreturn void mcc_cli_unknown_argument(char *arg);

#endif // MCC_DRIVER_H
