#include <stddef.h>

void *mccrt_memcpy(void *dst, const void *src, size_t n) {
  unsigned char *d = dst;
  const unsigned char *s = src;
  for (size_t i = 0; i < n; i++)
    d[i] = s[i];
  return dst;
}

void *mccrt_memset(void *dst, int c, size_t n) {
  unsigned char *d = dst;
  for (size_t i = 0; i < n; i++)
    d[i] = (unsigned char)c;
  return dst;
}

int mccrt_memcmp(const void *a, const void *b, size_t n) {
  const unsigned char *x = a;
  const unsigned char *y = b;
  for (size_t i = 0; i < n; i++)
    if (x[i] != y[i])
      return x[i] - y[i];
  return 0;
}

void *memcpy(void *dst, const void *src, size_t n) {
  return mccrt_memcpy(dst, src, n);
}

void *memset(void *dst, int c, size_t n) {
  return mccrt_memset(dst, c, n);
}

int memcmp(const void *a, const void *b, size_t n) {
  return mccrt_memcmp(a, b, n);
}
