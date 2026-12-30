// allocator_type of the string streams.
#include <cstdio>
#include <memory>
#include <sstream>
#include <type_traits>
int main() {
  bool ok = std::is_same_v<std::stringstream::allocator_type, std::allocator<char>>
      && std::is_same_v<std::istringstream::allocator_type, std::allocator<char>>
      && std::is_same_v<std::ostringstream::allocator_type, std::allocator<char>>;
  std::printf("%d\n", ok);
}
