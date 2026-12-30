// is_const and is_volatile do not need the definition of the class they are asked about.
#include <cstdio>
#include <type_traits>
template <class T> struct Bad { static_assert(sizeof(T) > 100, "instantiated"); };
int main() {
    std::printf("%d %d %d\n", std::is_const_v<const Bad<int>>, std::is_const<Bad<int>>::value, std::is_volatile_v<Bad<int>>);
}
