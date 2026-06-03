#ifndef MCCRT_H
#define MCCRT_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  unsigned int gp_offset;
  unsigned int fp_offset;
  void *overflow_arg_area;
  void *reg_save_area;
} __mcc_va_list_impl;

void *__mcc_va_arg_mem(__mcc_va_list_impl *ap, int size, int align);
void *__mcc_va_arg_gp(__mcc_va_list_impl *ap, int size, int align);
void *__mcc_va_arg_fp(__mcc_va_list_impl *ap, int size, int align);

void __mcc_bitint_zero(void *dst, unsigned long bytes);
void __mcc_bitint_copy(void *dst, const void *src, unsigned long bytes);
int __mcc_bitint_ucmp(const void *lhs, const void *rhs, unsigned long bytes);

void *mccrt_memcpy(void *dst, const void *src, size_t n);
void *mccrt_memset(void *dst, int c, size_t n);
int mccrt_memcmp(const void *a, const void *b, size_t n);

#ifdef __cplusplus
}
#endif

#endif
