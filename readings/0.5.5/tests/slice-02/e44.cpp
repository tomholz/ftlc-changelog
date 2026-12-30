#include <compare>
#include <cstdio>
#include <type_traits>
int main(int c, char**) { auto s = std::strong_ordering::less; auto w = std::weak_ordering::greater; auto p = std::partial_ordering::unordered; auto r = c ? s : w; auto q = c ? p : s; printf("%d %d %d %d\n", std::is_same_v<decltype(r), std::weak_ordering>, std::is_same_v<decltype(q), std::partial_ordering>, r < 0, q == p); }
