#include <stdio.h>
#include <string.h>
/* The six bytes of a long double that hold no part of the value, after a conversion from double wrote it.
   fill() leaves 0xFF bytes on the stack, where the compiler may put a temporary. */
__attribute__((noinline)) static void fill(void) { volatile unsigned char s[512]; for (int i = 0; i < 512; i++) s[i] = 0xFF; }
__attribute__((noinline)) static void conv(long double *to, double a) { *to = a; }
static int zero(const unsigned char *p) { int z = 1; for (int i = 10; i < 16; i++) z &= p[i] == 0; return z; }
int main(int argc, char **argv) {
    _Alignas(16) unsigned char b[16];
    (void)argv;
    memset(b, 0xFF, 16);
    fill();
    conv((long double *)b, argc + 0.5);
    printf("convert: padding zero %d\n", zero(b));
    return 0;
}
