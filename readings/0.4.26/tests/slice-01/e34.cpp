#include <compare>
#include <cstdio>
#include <type_traits>
struct Mark { int k; };
template <class T> Mark operator<=>(const T&, const T&) { return {9}; }
int main() {
    __int128 a = (__int128)1 << 100, b = 5;
    auto r = a <=> b;
    std::printf("%d %d\n", (int)std::is_same_v<decltype(r), std::strong_ordering>, (int)sizeof(b <=> a));
}
