#include <stdio.h>
unsigned total;
__attribute__((noinline, noipa)) void tick(void) { total += 3; __asm__ volatile("" ::: "memory"); }
__attribute__((noinline)) unsigned walk(const unsigned char *p, unsigned *q, int n) {
  unsigned s = 0;
  unsigned y = p[0] + *q;
  if (y == 77777) return 1;
  do {
    unsigned x = p[0] + *q;
    if (x & 1) s += x; else s ^= x + 9;
    tick();
    unsigned v = *q;
    *q = v + 5;
    unsigned z = p[1] + v;
    s = s * 3 + z;
    ++p;
  } while (--n);
  return s;
}
int main(void) {
  unsigned char b[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  unsigned q = 10;
  printf("%u\n", walk(b, &q, 6));
  return 0;
}
