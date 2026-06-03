#!/bin/bash
mcc=$1

tmp=`mktemp -d /tmp/mcc-test-XXXXXX`
trap 'rm -rf $tmp' INT TERM HUP EXIT
echo > $tmp/empty.c

check() {
    if [ $? -eq 0 ]; then
        echo "testing $1 ... passed"
    else
        echo "testing $1 ... failed"
        exit 1
    fi
}

# -o
rm -f $tmp/out
./mcc -c -o $tmp/out $tmp/empty.c
[ -f $tmp/out ]
check -o

# --help
$mcc --help 2>&1 | grep -q mcc
check --help

# -S
echo 'int main() {}' | $mcc -S -o- -xc - | grep -q 'main:'
check -S

# Default output file
rm -f $tmp/out.o $tmp/out.s
echo 'int main() {}' > $tmp/out.c
(cd $tmp; $OLDPWD/$mcc -c out.c)
[ -f $tmp/out.o ]
check 'default output file'

(cd $tmp; $OLDPWD/$mcc -c -S out.c)
[ -f $tmp/out.s ]
check 'default output file'

# Multiple input files
rm -f $tmp/foo.o $tmp/bar.o
echo 'int x;' > $tmp/foo.c
echo 'int y;' > $tmp/bar.c
(cd $tmp; $OLDPWD/$mcc -c $tmp/foo.c $tmp/bar.c)
[ -f $tmp/foo.o ] && [ -f $tmp/bar.o ]
check 'multiple input files'

rm -f $tmp/foo.s $tmp/bar.s
echo 'int x;' > $tmp/foo.c
echo 'int y;' > $tmp/bar.c
(cd $tmp; $OLDPWD/$mcc -c -S $tmp/foo.c $tmp/bar.c)
[ -f $tmp/foo.s ] && [ -f $tmp/bar.s ]
check 'multiple input files'

# Run linker
rm -f $tmp/foo
echo 'int main() { return 0; }' | $mcc -o $tmp/foo -xc -xc -
$tmp/foo
check linker

rm -f $tmp/foo
echo 'int bar(); int main() { return bar(); }' > $tmp/foo.c
echo 'int bar() { return 42; }' > $tmp/bar.c
$mcc -o $tmp/foo $tmp/foo.c $tmp/bar.c
$tmp/foo
[ "$?" = 42 ]
check linker

# a.out
rm -f $tmp/a.out
echo 'int main() {}' > $tmp/foo.c
(cd $tmp; $OLDPWD/$mcc foo.c)
[ -f $tmp/a.out ]
check a.out

# -E
echo foo > $tmp/out
echo "#include \"$tmp/out\"" | $mcc -E -xc - | grep -q foo
check -E

echo foo > $tmp/out1
echo "#include \"$tmp/out1\"" | $mcc -E -o $tmp/out2 -xc -
cat $tmp/out2 | grep -q foo
check '-E and -o'

# -I
mkdir $tmp/dir
echo foo > $tmp/dir/i-option-test
echo "#include \"i-option-test\"" | $mcc -I$tmp/dir -E -xc - | grep -q foo
check -I

# -D
echo foo | $mcc -Dfoo -E -xc - | grep -q 1
check -D

# -D
echo foo | $mcc -Dfoo=bar -E -xc - | grep -q bar
check -D

# -U
echo foo | $mcc -Dfoo=bar -Ufoo -E -xc - | grep -q foo
check -U

# ignored options
$mcc -c -O -Wall -g -std=c11 -ffreestanding -fno-builtin \
         -fno-omit-frame-pointer -fno-stack-protector -fno-strict-aliasing \
         -m64 -mno-red-zone -w -o /dev/null $tmp/empty.c
check 'ignored options'

# BOM marker
printf '\xef\xbb\xbfxyz\n' | $mcc -E -o- -xc - | grep -q '^xyz'
check 'BOM marker'

# Inline functions
echo 'inline void foo() {}' > $tmp/inline1.c
echo 'inline void foo() {}' > $tmp/inline2.c
echo 'int main() { return 0; }' > $tmp/inline3.c
$mcc -o /dev/null $tmp/inline1.c $tmp/inline2.c $tmp/inline3.c
check inline

echo 'extern inline void foo() {}' > $tmp/inline1.c
echo 'int foo(); int main() { foo(); }' > $tmp/inline2.c
$mcc -o /dev/null $tmp/inline1.c $tmp/inline2.c
check inline

echo 'static inline void f1() {}' | $mcc -o- -S -xc - | grep -v -q f1:
check inline

echo 'static inline void f1() {} void foo() { f1(); }' | $mcc -o- -S -xc - | grep -q f1:
check inline

echo 'static inline void f1() {} static inline void f2() { f1(); } void foo() { f1(); }' | $mcc -o- -S -xc - | grep -q f1:
check inline

echo 'static inline void f1() {} static inline void f2() { f1(); } void foo() { f1(); }' | $mcc -o- -S -xc - | grep -v -q f2:
check inline

echo 'static inline void f1() {} static inline void f2() { f1(); } void foo() { f2(); }' | $mcc -o- -S -xc - | grep -q f1:
check inline

echo 'static inline void f1() {} static inline void f2() { f1(); } void foo() { f2(); }' | $mcc -o- -S -xc - | grep -q f2:
check inline

echo 'static inline void f2(); static inline void f1() { f2(); } static inline void f2() { f1(); } void foo() {}' | $mcc -o- -S -xc - | grep -v -q f1:
check inline

echo 'static inline void f2(); static inline void f1() { f2(); } static inline void f2() { f1(); } void foo() {}' | $mcc -o- -S -xc - | grep -v -q f2:
check inline

echo 'static inline void f2(); static inline void f1() { f2(); } static inline void f2() { f1(); } void foo() { f1(); }' | $mcc -o- -S -xc - | grep -q f1:
check inline

echo 'static inline void f2(); static inline void f1() { f2(); } static inline void f2() { f1(); } void foo() { f1(); }' | $mcc -o- -S -xc - | grep -q f2:
check inline

echo 'static inline void f2(); static inline void f1() { f2(); } static inline void f2() { f1(); } void foo() { f2(); }' | $mcc -o- -S -xc - | grep -q f1:
check inline

echo 'static inline void f2(); static inline void f1() { f2(); } static inline void f2() { f1(); } void foo() { f2(); }' | $mcc -o- -S -xc - | grep -q f2:
check inline

# -idirafter
mkdir -p $tmp/dir1 $tmp/dir2
echo foo > $tmp/dir1/idirafter
echo bar > $tmp/dir2/idirafter
echo "#include \"idirafter\"" | $mcc -I$tmp/dir1 -I$tmp/dir2 -E -xc - | grep -q foo
check -idirafter
echo "#include \"idirafter\"" | $mcc -idirafter $tmp/dir1 -I$tmp/dir2 -E -xc - | grep -q bar
check -idirafter

# -fcommon
echo 'int foo;' | $mcc -S -o- -xc - | grep -q '\.comm foo'
check '-fcommon (default)'

echo 'int foo;' | $mcc -fcommon -S -o- -xc - | grep -q '\.comm foo'
check '-fcommon'

# -fno-common
echo 'int foo;' | $mcc -fno-common -S -o- -xc - | grep -q '^foo:'
check '-fno-common'

# -include
echo foo > $tmp/out.h
echo bar | $mcc -include $tmp/out.h -E -o- -xc - | grep -q -z 'foo.*bar'
check -include
echo NULL | $mcc -Iinclude -include stdio.h -E -o- -xc - | grep -q 0
check -include

# -x
echo 'int x;' | $mcc -c -xc -o $tmp/foo.o -
check -xc
echo 'x:' | $mcc -c -x assembler -o $tmp/foo.o -
check '-x assembler'

echo 'int x;' > $tmp/foo.c
$mcc -c -x assembler -x none -o $tmp/foo.o $tmp/foo.c
check '-x none'

# -E
echo foo | $mcc -E - | grep -q foo
check -E

# .a file
echo 'void foo() {}' | $mcc -c -xc -o $tmp/foo.o -
echo 'void bar() {}' | $mcc -c -xc -o $tmp/bar.o -
ar rcs $tmp/foo.a $tmp/foo.o $tmp/bar.o
echo 'void foo(); void bar(); int main() { foo(); bar(); }' > $tmp/main.c
$mcc -o $tmp/foo $tmp/main.c $tmp/foo.a
check '.a'

# .so file
echo 'void foo() {}' | cc -fPIC -c -xc -o $tmp/foo.o -
echo 'void bar() {}' | cc -fPIC -c -xc -o $tmp/bar.o -
cc -shared -o $tmp/foo.so $tmp/foo.o $tmp/bar.o
echo 'void foo(); void bar(); int main() { foo(); bar(); }' > $tmp/main.c
$mcc -o $tmp/foo $tmp/main.c $tmp/foo.so
check '.so'

$mcc -hashmap-test
check 'hashmap'

# -M
echo '#include "out2.h"' > $tmp/out.c
echo '#include "out3.h"' >> $tmp/out.c
touch $tmp/out2.h $tmp/out3.h
$mcc -M -I$tmp $tmp/out.c | grep -q -z '^out.o: .*/out\.c .*/out2\.h .*/out3\.h'
check -M

# -MF
$mcc -MF $tmp/mf -M -I$tmp $tmp/out.c
grep -q -z '^out.o: .*/out\.c .*/out2\.h .*/out3\.h' $tmp/mf
check -MF

# -MP
$mcc -MF $tmp/mp -MP -M -I$tmp $tmp/out.c
grep -q '^.*/out2.h:' $tmp/mp
check -MP
grep -q '^.*/out3.h:' $tmp/mp
check -MP

# -MT
$mcc -MT foo -M -I$tmp $tmp/out.c | grep -q '^foo:'
check -MT
$mcc -MT foo -MT bar -M -I$tmp $tmp/out.c | grep -q '^foo bar:'
check -MT

# -MD
echo '#include "out2.h"' > $tmp/md2.c
echo '#include "out3.h"' > $tmp/md3.c
(cd $tmp; $OLDPWD/$mcc -c -MD -I. md2.c md3.c)
grep -q -z '^md2.o:.* md2\.c .* ./out2\.h' $tmp/md2.d
check -MD
grep -q -z '^md3.o:.* md3\.c .* ./out3\.h' $tmp/md3.d
check -MD

$mcc -c -MD -MF $tmp/md-mf.d -I. -o $tmp/md-mf.o $tmp/md2.c
grep -q -z '^md2.o:.*md2\.c .*/out2\.h' $tmp/md-mf.d
check -MD

echo 'extern int bar; int foo() { return bar; }' | $mcc -fPIC -xc -c -o $tmp/foo.o -
cc -shared -o $tmp/foo.so $tmp/foo.o
echo 'int foo(); int bar=3; int main() { foo(); }' > $tmp/main.c
$mcc -o $tmp/foo $tmp/main.c $tmp/foo.so
check -fPIC

# #include_next
mkdir -p $tmp/next1 $tmp/next2 $tmp/next3
echo '#include "file1.h"' > $tmp/file.c
echo '#include_next "file1.h"' > $tmp/next1/file1.h
echo '#include_next "file2.h"' > $tmp/next2/file1.h
echo 'foo' > $tmp/next3/file2.h
$mcc -I$tmp/next1 -I$tmp/next2 -I$tmp/next3 -E $tmp/file.c | grep -q foo
check '#include_next'

# -static
echo 'extern int bar; int foo() { return bar; }' > $tmp/foo.c
echo 'int foo(); int bar=3; int main() { foo(); }' > $tmp/bar.c
$mcc -static -o $tmp/foo $tmp/foo.c $tmp/bar.c
check -static
file $tmp/foo | grep -q 'statically linked'
check -static

# -shared
echo 'extern int bar; int foo() { return bar; }' > $tmp/foo.c
echo 'int foo(); int bar=3; int main() { foo(); }' > $tmp/bar.c
$mcc -fPIC -shared -o $tmp/foo.so $tmp/foo.c $tmp/bar.c
check -shared

# -L
echo 'extern int bar; int foo() { return bar; }' > $tmp/foo.c
$mcc -fPIC -shared -o $tmp/libfoobar.so $tmp/foo.c
echo 'int foo(); int bar=3; int main() { foo(); }' > $tmp/bar.c
$mcc -o $tmp/foo $tmp/bar.c -L$tmp -lfoobar
check -L

# -Wl,
echo 'int foo() {}' | $mcc -c -o $tmp/foo.o -xc -
echo 'int foo() {}' | $mcc -c -o $tmp/bar.o -xc -
echo 'int main() {}' | $mcc -c -o $tmp/baz.o -xc -
cc -Wl,-z,muldefs,--gc-sections -o $tmp/foo $tmp/foo.o $tmp/bar.o $tmp/baz.o
check -Wl,

# -Xlinker
echo 'int foo() {}' | $mcc -c -o $tmp/foo.o -xc -
echo 'int foo() {}' | $mcc -c -o $tmp/bar.o -xc -
echo 'int main() {}' | $mcc -c -o $tmp/baz.o -xc -
cc -Xlinker -z -Xlinker muldefs -Xlinker --gc-sections -o $tmp/foo $tmp/foo.o $tmp/bar.o $tmp/baz.o
check -Xlinker


# C23 digit separators and static_assert
cat > $tmp/c23-basic.c <<EOF
static_assert(1'000'000 == 1000000);
int main(void) { return 0; }
EOF
$mcc -std=c23 -c $tmp/c23-basic.c -o $tmp/c23-basic.o
check 'C23 digit separators and static_assert'

# C23 standard attributes
cat > $tmp/attrs.c <<EOF
[[nodiscard]] int f(void) { return 1; }
int main(void) { [[maybe_unused]] int x; f(); return 0; }
EOF
$mcc -std=c23 -Wall -Wextra -c $tmp/attrs.c -o $tmp/attrs.o 2>$tmp/attrs.err
grep -q 'nodiscard' $tmp/attrs.err && ! grep -q 'unused variable' $tmp/attrs.err
check 'C23 nodiscard and maybe_unused'

# Werror + Wunused
cat > $tmp/werror.c <<EOF
int main(void) { int x; return 0; }
EOF
! $mcc -Wall -Wextra -Werror -c $tmp/werror.c -o $tmp/werror.o 2>$tmp/werror.err
grep -q 'unused variable' $tmp/werror.err
check 'Werror unused'

# Wimplicit-function-declaration
cat > $tmp/implicit.c <<EOF
int main(void) { return missing_function(); }
EOF
$mcc -Wall -c $tmp/implicit.c -o $tmp/implicit.o 2>$tmp/implicit.err
grep -q 'implicit declaration' $tmp/implicit.err
check 'Wimplicit-function-declaration'

# builtins
cat > $tmp/builtins.c <<EOF
int main(void) {
  char a[4];
  char b[4];
  __builtin_memset(a, 'A', 3);
  a[3] = 0;
  __builtin_memcpy(b, a, 4);
  return b[0] == 'A' && b[2] == 'A' && b[3] == 0 ? 0 : 1;
}
EOF
$mcc $tmp/builtins.c -o $tmp/builtins
$tmp/builtins
check 'builtin memcpy/memset'

echo 'int main(void) { __builtin_trap(); }' | $mcc -S -o- -xc - | grep -q 'ud2'
check 'builtin trap'

echo OK

# Diagnostics rendering
cat > $tmp/diag.c <<EOF2
int main(void) {
  return missing_again();
}
EOF2
$mcc -Wall -c $tmp/diag.c -o $tmp/diag.o 2>$tmp/diag.err
grep -q '|   return missing_again();' $tmp/diag.err && grep -q '^ .*\^.* implicit declaration' $tmp/diag.err
check 'diagnostic source caret'

# Varargs: GP registers, overflow args and FP args
cat > $tmp/varargs005.c <<EOF2
#include <stdarg.h>
int isum(int n, ...) {
  va_list ap;
  va_start(ap, n);
  int s = 0;
  for (int i = 0; i < n; i++)
    s += va_arg(ap, int);
  return s;
}
double dsum(int n, ...) {
  va_list ap;
  va_start(ap, n);
  double s = 0;
  for (int i = 0; i < n; i++)
    s += va_arg(ap, double);
  return s;
}
int main(void) {
  if (isum(8, 1, 2, 3, 4, 5, 6, 7, 8) != 36)
    return 1;
  if ((int)dsum(3, 1.5, 2.5, 3.0) != 7)
    return 2;
  return 0;
}
EOF2
$mcc $tmp/varargs005.c -o $tmp/varargs005
$tmp/varargs005
check 'varargs gp/fp/overflow'

# Struct return by value
cat > $tmp/structret005.c <<EOF2
struct Pair { long a; long b; };
struct Big { long a; long b; long c; };
struct Pair pair(long a, long b) { struct Pair p = {a, b}; return p; }
struct Big big(long a, long b, long c) { struct Big x = {a, b, c}; return x; }
int main(void) {
  struct Pair p = pair(11, 31);
  struct Big b = big(3, 4, 5);
  return p.a == 11 && p.b == 31 && b.a == 3 && b.b == 4 && b.c == 5 ? 0 : 1;
}
EOF2
$mcc $tmp/structret005.c -o $tmp/structret005
$tmp/structret005
check 'struct return by value'

# GNU asm parser accepts qualifiers, operands and clobbers.
cat > $tmp/asm005.c <<EOF2
int main(void) {
  __asm__ __volatile__("nop" ::: "memory");
  return 0;
}
EOF2
$mcc $tmp/asm005.c -o $tmp/asm005
$tmp/asm005
check 'GNU inline asm qualifiers operands clobbers'

# Atomic compare/exchange smoke test
cat > $tmp/atomic005.c <<EOF2
int main(void) {
  int value = 1;
  int old = 1;
  if (!__builtin_compare_and_swap(&value, &old, 7))
    return 1;
  if (value != 7 || old != 1)
    return 2;
  int prev = __builtin_atomic_exchange(&value, 9);
  return prev == 7 && value == 9 ? 0 : 3;
}
EOF2
$mcc $tmp/atomic005.c -o $tmp/atomic005
$tmp/atomic005
check 'atomic builtins smoke'

# stdarg exposes builtin names through working compiler macros.
cat > $tmp/vabuiltins005.c <<EOF2
#include <stdarg.h>
int first(int n, ...) {
  va_list ap;
  __builtin_va_start(ap, n);
  return __builtin_va_arg(ap, int);
}
int main(void) { return first(1, 42) == 42 ? 0 : 1; }
EOF2
$mcc $tmp/vabuiltins005.c -o $tmp/vabuiltins005
$tmp/vabuiltins005
check '__builtin_va_start/__builtin_va_arg'

# GNU attributes on declarations
cat > $tmp/gnuattrs005.c <<EOF2
__attribute__((warn_unused_result)) int f(void) { return 1; }
int main(void) {
  int local __attribute__((unused));
  f();
  return 0;
}
EOF2
$mcc -Wall -Wextra -c $tmp/gnuattrs005.c -o $tmp/gnuattrs005.o 2>$tmp/gnuattrs005.err
grep -q 'nodiscard' $tmp/gnuattrs005.err && ! grep -q 'unused variable' $tmp/gnuattrs005.err
check 'GNU declaration attributes'

# Backend emission quality checks
echo 'int main() { return 0; }' | $mcc -S -o- -xc - | grep -q 'xor %eax, %eax'
check 'codegen zero return uses xor'

echo 'int f(unsigned int *p) { return *p == 0; }' | $mcc -S -o- -xc - | grep -q 'mov (%rax), %eax'
check 'codegen unsigned int load zero-extends'

echo 'void f() {}' | $mcc -S -o- -xc - | grep -v -q 'sub \$0, %rsp'
check 'codegen skips empty stack adjustment'

echo 'struct S { long a; long b; long c; }; void f(struct S *p, struct S *q) { *p = *q; }' | $mcc -S -o- -xc - | grep -q 'mov 16(%rax), %r8'
check 'codegen struct copy uses word chunks'


# Code-size and assembly optimization pass
echo 'int main() { return 0; }' | $mcc -S -o- -xc - | grep -q '^  xor %eax, %eax$'
check 'optimizer tiny main returns with xor'

echo 'int main() { return 0; }' | $mcc -S -o- -xc - | grep -v -q '^  push %rbp$'
check 'optimizer omits frame for tiny main'

echo 'int main() { return 0; }' | $mcc -S -o- -xc - | grep -v -q '^  \.loc '
check 'debug locations disabled without -g'

echo 'int main() { return 0; }' | $mcc -g -S -o- -xc - | grep -q '^  \.loc '
check 'debug locations enabled with -g'

if command -v gcc >/dev/null 2>&1; then
  echo 'int main() { return 0; }' > $tmp/size-main.c
  $mcc -o $tmp/size-mcc $tmp/size-main.c
  gcc -o $tmp/size-gcc $tmp/size-main.c
  [ "$(stat -c %s $tmp/size-mcc)" -lt "$(stat -c %s $tmp/size-gcc)" ]
  check 'default tiny binary smaller than gcc'
fi

# 0.1.0 call/code-size cleanup pass
cat > $tmp/call-cleanup.c <<'EOS'
int printf(char *, ...);
void x(void) { printf("Olá\n"); }
int main(void) { x(); return 0; }
EOS
$mcc -S -o $tmp/call-cleanup.s $tmp/call-cleanup.c
! grep -q '__mcc_va_arg_' $tmp/call-cleanup.s
check 'stdarg helper functions are demand-emitted only'

grep -q '^  call x$' $tmp/call-cleanup.s
check 'known local function call is direct'

grep -q '^  call printf@PLT$' $tmp/call-cleanup.s
check 'known external function call uses PLT direct call'

grep -q '^  lea .*%rdi$' $tmp/call-cleanup.s
! grep -q '^  push %rax$' $tmp/call-cleanup.s
! grep -q '^  pop %rdi$' $tmp/call-cleanup.s
check 'simple scalar argument avoids push pop roundtrip'

# C23/GNU frontend completion
cat > $tmp/c23-rest.c <<'EOS'
static_assert(1);
constexpr int cx = 3;
int main() {
  _BitInt(9) x = 1'2'3;
  char8_t c = u8'a';
  enum E : unsigned char { A = 250 } e = A;
  return (int)x + c + e + __builtin_expect(0, 0) - 470;
}
EOS
$mcc -std=c23 -o $tmp/c23-rest $tmp/c23-rest.c
$tmp/c23-rest
check 'C23 _BitInt char8_t u8 char enum underlying constexpr builtin_expect'

cat > $tmp/label-rest.c <<'EOS'
int main() {
  goto decl;
decl:
  int x = 7;
  goto end;
end:
  return x - 7;
}
EOS
$mcc -std=c23 -o $tmp/label-rest $tmp/label-rest.c
$tmp/label-rest
check 'C23 labels before declarations and end labels'

cat > $tmp/va-native.c <<'EOS'
#include <stdarg.h>
int sum(int n, ...) {
  va_list ap;
  __builtin_va_start(ap, n);
  int s = 0;
  for (int i = 0; i < n; i++)
    s += __builtin_va_arg(ap, int);
  return s;
}
int main() { return sum(3, 10, 20, 12) - 42; }
EOS
$mcc -o $tmp/va-native $tmp/va-native.c
$tmp/va-native
check 'parser-native __builtin_va_start/__builtin_va_arg'

$mcc --print-targets | grep -q 'x86_64_sysv'
check 'target registry'

nm libmcc.a | grep -q '__udivti3'
nm libmcc.a | grep -q '__mcc_bitint_copy'
check 'compiler-rt 128-bit and _BitInt helpers'


# 0.1.1 resource-dir and runtime-linking cleanup
cat > $tmp/version-macro.c <<'EOS'
char *v = __VERSION__;
int main(void) { return v[0] != '1'; }
EOS
$mcc -o $tmp/version-macro $tmp/version-macro.c
$tmp/version-macro
check '__VERSION__ builtin macro'

mkdir -p $tmp/standalone-bin
cp ./mcc $tmp/standalone-bin/mcc
cat > $tmp/stdio-main.c <<'EOS'
#include <stdio.h>
int main(void) { printf("stdio ok\n"); return 0; }
EOS
$tmp/standalone-bin/mcc -o $tmp/stdio-main $tmp/stdio-main.c
$tmp/stdio-main | grep -q 'stdio ok'
check 'standalone driver finds stddef fallback for system stdio'

cat > $tmp/no-runtime.c <<'EOS'
int main(void) { return 0; }
EOS
$mcc -### -o $tmp/no-runtime $tmp/no-runtime.c 2> $tmp/no-runtime.link || true
! grep -q -- '-lmcc' $tmp/no-runtime.link
check 'libmcc is not linked when no MCC runtime symbol is referenced'

nm libmcc.a | grep -q '__mcc_va_arg_gp'
nm -D libmcc.so | grep -q '__mcc_va_arg_gp'
check 'libmcc static and shared runtime exports vararg helpers'
