#include <stdio.h>
constexpr unsigned _BitInt(5) x = 31;
constexpr signed _BitInt(5) m = 15;
static const int a[] = { x + (unsigned _BitInt(5))1 == 0, (x + (unsigned _BitInt(5))3) / (unsigned _BitInt(5))2, (x * x) >> 1, ~x, -x };
static const double d = (double)(x + (unsigned _BitInt(5))2);
static const unsigned _BitInt(5) arr[2] = { x + (unsigned _BitInt(5))6, x << 2 };
static const _Bool t = (_Bool)(x + (unsigned _BitInt(5))1);
static int sq(unsigned _BitInt(3) v) { int n = 0; do { v++; n++; } while (v != 0 && n < 100); return n; }
int main(void) {
    printf("%d %d %d %d %d %g %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4], d, (int)arr[0], (int)arr[1], t, sq(0));
}
