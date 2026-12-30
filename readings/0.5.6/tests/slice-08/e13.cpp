#include <vector>
#include <iterator>
#include <string>
#include <type_traits>
#include <cstdio>
int main() {
  std::printf("%d %d\n", (int)std::is_same<std::vector<int>::reverse_iterator, std::reverse_iterator<std::vector<int>::iterator>>::value,
    (int)std::is_same<std::string::reverse_iterator, std::reverse_iterator<std::string::iterator>>::value);
}
