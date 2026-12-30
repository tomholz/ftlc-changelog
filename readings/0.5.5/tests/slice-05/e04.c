#include <stdio.h>
constexpr __int128 k = 3;
constexpr unsigned _BitInt(100) b = 5;
static const double r[] = { k + (_Float128)0.5, k * (_Float16)1.5f16, k / (__float128)2, b + (_Float128)0.25, b * (_Float16)1.5f16 };
static const int c[] = { k < (_Float128)3.5, k == (_Float16)3, b > (_Float128)4.5, k < (_Float16)3.5f16, k != (_Float128)3.25 };
static_assert(k + (_Float128)0.5 == (_Float128)3.5);
int main(void) {
    __int128 one = 1;
    printf("%g %g %g %g %g %d%d%d%d%d %g\n", r[0], r[1], r[2], r[3], r[4], c[0], c[1], c[2], c[3], c[4], (double)((__int128)7 * (_Float128)0.5 + one));
}
