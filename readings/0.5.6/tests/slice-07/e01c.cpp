// The iterators of std::vector and std::string are class types; string_view and array are shown for comparison.
#include <array>
#include <cstdio>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
template <class C> constexpr int cls = std::is_class_v<typename C::iterator> && std::is_class_v<typename C::const_iterator>;
int main() { std::printf("%d%d\n", cls<std::string>, cls<std::vector<int>>); }
