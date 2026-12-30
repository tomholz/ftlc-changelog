#include <cstdio>
#include <string>
#include <type_traits>
#include <vector>
int main() {
  std::printf("%d %d %d\n", std::is_pointer_v<std::string::iterator>, std::is_pointer_v<std::vector<int>::iterator>,
              std::is_class_v<std::vector<int>::const_iterator>);
}
