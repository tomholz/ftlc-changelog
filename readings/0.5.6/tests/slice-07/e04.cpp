// insert_range on a string returns string::iterator and takes const_iterator.
#include <cstdio>
#include <string>
#include <type_traits>
#include <vector>
int main() {
  std::string s = "ad";
  std::vector<char> v{'b', 'c'};
  auto it = s.insert_range(s.cbegin() + 1, v);
  std::printf("%s %d\n", s.c_str(), (int)(std::is_same_v<decltype(it), std::string::iterator> && !std::is_pointer_v<decltype(it)>));
}
