#include <cstdio>
#include <iterator>
#include <string>
#include <type_traits>
#include <vector>
using I = std::vector<int>::iterator;
void f(int*) { std::printf("pointer\n"); }
void f(I) { std::printf("iterator\n"); }
int main() {
  std::vector<int> v{1, 2, 3};
  f(v.data());
  f(v.begin());
  static_assert(!std::is_pointer_v<I> && std::contiguous_iterator<I>);
  static_assert(std::is_same_v<decltype(v.rbegin().base()), I>);
  static_assert(std::is_same_v<std::string::reverse_iterator, std::reverse_iterator<std::string::iterator>>);
}
