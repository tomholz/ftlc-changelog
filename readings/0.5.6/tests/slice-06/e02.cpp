#include <cstdio>
#include <iterator>
#include <list>
#include <string>
#include <type_traits>
#include <vector>
template <class C> constexpr bool std_rev = std::is_same_v<typename C::reverse_iterator, std::reverse_iterator<typename C::iterator>>;
int main() {
  std::printf("%d %d %d\n", std_rev<std::string>, std_rev<std::vector<int>>, std_rev<std::list<int>>);
}
