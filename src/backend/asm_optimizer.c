#include <mcc/codegen.h>

#include <ctype.h>

static bool startswith(char *s, char *prefix) {
  return strncmp(s, prefix, strlen(prefix)) == 0;
}

static bool is_same_reg_move(char *line) {
  char a[32], b[32];
  return sscanf(line, "  mov %31[^,], %31s", a, b) == 2 && !strcmp(a, b);
}

static bool is_zero_addsub(char *line) {
  return startswith(line, "  add $0,") || startswith(line, "  sub $0,");
}

static char *canonical_zero(char *line) {
  static char buf[64];
  char reg[32];
  if (sscanf(line, "  mov $0, %31s", reg) != 1)
    return NULL;

  if (!strcmp(reg, "%rax") || !strcmp(reg, "%eax"))
    return "  xor %eax, %eax";
  if (!strcmp(reg, "%rdx") || !strcmp(reg, "%edx"))
    return "  xor %edx, %edx";
  if (!strcmp(reg, "%rdi") || !strcmp(reg, "%edi"))
    return "  xor %edi, %edi";
  if (!strcmp(reg, "%rsi") || !strcmp(reg, "%esi"))
    return "  xor %esi, %esi";
  if (!strcmp(reg, "%rcx") || !strcmp(reg, "%ecx"))
    return "  xor %ecx, %ecx";
  if (!strcmp(reg, "%r8") || !strcmp(reg, "%r8d"))
    return "  xor %r8d, %r8d";
  if (!strcmp(reg, "%r9") || !strcmp(reg, "%r9d"))
    return "  xor %r9d, %r9d";
  if (!strcmp(reg, "%r10") || !strcmp(reg, "%r10d"))
    return "  xor %r10d, %r10d";
  if (!strcmp(reg, "%r11") || !strcmp(reg, "%r11d"))
    return "  xor %r11d, %r11d";

  snprintf(buf, sizeof(buf), "  mov $0, %s", reg);
  return buf;
}

static char *jump_target(char *line) {
  if (!startswith(line, "  jmp "))
    return NULL;
  char *target = line + 6;
  if (!target[0] || target[0] == '*')
    return NULL;
  return target;
}

static bool is_label_for(char *line, char *target) {
  size_t n = strlen(target);
  return !strncmp(line, target, n) && line[n] == ':' && line[n + 1] == '\0';
}



static bool uses_rax_value(char *line) {
  if (!line)
    return false;
  if (strstr(line, "(%rax)"))
    return true;
  if (startswith(line, "  mov %rax,") || startswith(line, "  mov %eax,") ||
      startswith(line, "  mov %ax,") || startswith(line, "  mov %al,"))
    return true;
  if (startswith(line, "  add %rax,") || startswith(line, "  sub %rax,") ||
      startswith(line, "  cmp %") || startswith(line, "  test %rax,"))
    return true;
  return false;
}

static bool rewrite_lea_rax_mov(char *line, char *next, char *next2, FILE *out) {
  char addr[256], dst[32];
  if (!next)
    return false;
  if (sscanf(line, "  lea %255[^,], %%rax", addr) != 1)
    return false;
  if (sscanf(next, "  mov %%rax, %31s", dst) != 1)
    return false;
  if (dst[0] != '%' || uses_rax_value(next2))
    return false;
  fprintf(out, "  lea %s, %s\n", addr, dst);
  return true;
}

static char *next_significant(StringArray *lines, int idx) {
  for (int i = idx + 1; i < lines->len; i++) {
    char *s = lines->data[i];
    if (!s[0] || startswith(s, "  .loc"))
      continue;
    return s;
  }
  return NULL;
}

static StringArray split_lines(char *asm_text) {
  StringArray lines = {};
  char *p = asm_text;
  while (*p) {
    char *q = strchr(p, '\n');
    if (!q) {
      strarray_push(&lines, strdup(p));
      break;
    }
    strarray_push(&lines, strndup(p, q - p));
    p = q + 1;
  }
  return lines;
}

char *mcc_optimize_asm(char *asm_text, size_t *len) {
  StringArray lines = split_lines(asm_text);

  char *buf = NULL;
  size_t buflen = 0;
  FILE *out = open_memstream(&buf, &buflen);

  for (int i = 0; i < lines.len; i++) {
    char *line = lines.data[i];

    if (is_zero_addsub(line) || is_same_reg_move(line))
      continue;

    char *target = jump_target(line);
    if (target) {
      char *next = next_significant(&lines, i);
      if (next && is_label_for(next, target))
        continue;
    }

    if (i + 1 < lines.len && rewrite_lea_rax_mov(line, lines.data[i + 1],
                                              i + 2 < lines.len ? lines.data[i + 2] : NULL, out)) {
      i++;
      continue;
    }

    if (!strcmp(line, "  mov %rbp, %rsp") && i + 1 < lines.len &&
        !strcmp(lines.data[i + 1], "  pop %rbp")) {
      fprintf(out, "  leave\n");
      i++;
      continue;
    }

    char *zero = canonical_zero(line);
    if (zero) {
      fprintf(out, "%s\n", zero);
      continue;
    }

    fprintf(out, "%s\n", line);
  }

  fclose(out);
  *len = buflen;
  return buf;
}
