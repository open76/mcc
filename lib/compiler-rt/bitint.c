#include <stddef.h>

void __mcc_bitint_zero(void *dst, unsigned long bytes) {
  unsigned char *p = dst;
  for (unsigned long i = 0; i < bytes; i++)
    p[i] = 0;
}

void __mcc_bitint_copy(void *dst, const void *src, unsigned long bytes) {
  unsigned char *d = dst;
  const unsigned char *s = src;
  for (unsigned long i = 0; i < bytes; i++)
    d[i] = s[i];
}

int __mcc_bitint_ucmp(const void *lhs, const void *rhs, unsigned long bytes) {
  const unsigned char *a = lhs;
  const unsigned char *b = rhs;
  for (unsigned long i = bytes; i > 0; i--) {
    unsigned char x = a[i - 1];
    unsigned char y = b[i - 1];
    if (x != y)
      return x > y ? 1 : -1;
  }
  return 0;
}
