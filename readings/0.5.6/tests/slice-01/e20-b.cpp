#include <cstdio>
constexpr __int128 a = (__int128)5; static_assert((unsigned __int128)a == 5);
struct X { operator unsigned __int128() const { return 7; } };
int main() { X x; std::printf("%d\n", (int)(unsigned __int128)x + (int)(__int128)x); }
