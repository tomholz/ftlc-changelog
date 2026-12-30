#include <algorithm>
#include <cstdio>
#include <type_traits>
#include <utility>
const int a = 1;
int b = 2, c = 4;
auto& pick(bool q) { return q ? a : a; }
auto&& mixed(bool q) { return q ? a : b; }
auto&& moved(bool q) { return q ? std::move(b) : std::move(c); }
auto& big() { return std::max(b, c); }
static_assert(std::is_same_v<decltype(pick(true)), const int&>);
static_assert(std::is_same_v<decltype(mixed(true)), const int&>);
static_assert(std::is_same_v<decltype(moved(true)), int&&>);
int main() {
    std::printf("%d %d %d %d\n", &pick(true) == &a, &mixed(false) == &b, &static_cast<const int&>(moved(true)) == &b, &big() == &c);
}
