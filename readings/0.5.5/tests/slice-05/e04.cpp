#include <cstdio>
int main() {
    __int128 i = 3;
    static_assert((__int128)3 + (__float128)0.5 == (__float128)3.5);
    constexpr __float128 q = (__int128)3 * (__float128)0.5;
    constexpr bool less = (__int128)1 < (__float128)1.5;
    printf("%d %d %d\n", (int)(q * 10), less, (int)((i + (__float128)0.75) * 4));
}
