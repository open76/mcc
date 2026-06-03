typedef struct {
  unsigned int gp_offset;
  unsigned int fp_offset;
  void *overflow_arg_area;
  void *reg_save_area;
} __mcc_va_list_impl;

static unsigned long align_up(unsigned long value, unsigned long align) {
  return (value + align - 1) & ~(align - 1);
}

void *__mcc_va_arg_mem(__mcc_va_list_impl *ap, int size, int align) {
  unsigned long p = (unsigned long)ap->overflow_arg_area;
  if (align > 8)
    p = align_up(p, 16);
  ap->overflow_arg_area = (void *)align_up(p + size, 8);
  return (void *)p;
}

void *__mcc_va_arg_gp(__mcc_va_list_impl *ap, int size, int align) {
  if (ap->gp_offset >= 48)
    return __mcc_va_arg_mem(ap, size, align);

  unsigned char *base = ap->reg_save_area;
  void *slot = base + ap->gp_offset;
  ap->gp_offset += 8;
  return slot;
}

void *__mcc_va_arg_fp(__mcc_va_list_impl *ap, int size, int align) {
  if (ap->fp_offset >= 112)
    return __mcc_va_arg_mem(ap, size, align);

  unsigned char *base = ap->reg_save_area;
  void *slot = base + ap->fp_offset;
  ap->fp_offset += 8;
  return slot;
}
