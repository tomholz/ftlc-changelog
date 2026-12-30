#include <cstdio>
constexpr __int128 big(int n) { return (__int128)n << 100; }
int run = 5;
struct S {
    static constexpr __int128 a[3] = {big(1), big(2) + 3, 7};
    static constexpr unsigned __int128 b[] = {~(unsigned __int128)0, (unsigned __int128)big(3)};
    static inline const __int128 c[2] = {big(4), -big(5)};
};
static_assert(S::a[1] == big(2) + 3);
int main() { printf("%d %d %d %d %d\n", (int)(S::a[0] >> 100), (int)S::a[1], (int)(S::b[1] >> 100), (int)(S::c[1] >> 100), S::b[0] == ~(unsigned __int128)0); }
