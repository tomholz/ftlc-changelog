// The comparison category types do not convert to arithmetic types.
#include <compare>
#include <cstdio>
#include <type_traits>
int f(int) { return 1; }
int f(...) { return 2; }
int main() {
    std::printf("%d %d %d %d\n", f(1 <=> 2), std::is_convertible_v<std::strong_ordering, int>,
                std::is_convertible_v<std::partial_ordering, bool>, std::is_convertible_v<std::weak_ordering, double>);
}
