#include <stdio.h>
#define N __attribute__((noinline))
struct S { signed char a; unsigned char b; short c; unsigned short d; };
static inline void put(struct S* s, int x, int y) { s->a = x + y; s->b = x - y; s->c = x * 3 + y; s->d = x << 5; }
static inline void fill(signed char* p, unsigned char* q, int n, int x) { for (int i = 0; i < n; i++) p[i] = x + i, q[i] = x - i * 7; }
N int f(int x, int y) { struct S s; put(&s, x, y); return s.a * 1000 + s.b; }
N int g(int x, int y) { struct S s; put(&s, x, y); struct S t = s; return t.c ^ t.d; }
N int h(int x) { signed char p[4]; unsigned char q[4]; fill(p, q, 4, x); return p[0] + p[1] * 3 + p[2] * 5 + p[3] * 7 + q[0] + q[1] * 11 + q[2] * 13 + q[3] * 17; }
N int k(int* z, int x) { signed char c[2]; signed char* p = c; for (int i = 0; i < 2; i++) p[i] = z[i] | x; return c[0] < c[1]; }
int main(void) {
    int z[2] = {200, 100};
    printf("%d %d %d %d\n", f(100, 100), g(30000, 9), h(126), k(z, 1));
}
