#include <version>
#include <cstdio>
int main() {
#ifdef __cpp_lib_flat_map
  std::puts("flat_map defined");
#else
  std::puts("flat_map not defined");
#endif
#ifdef __cpp_lib_flat_set
  std::puts("flat_set defined");
#else
  std::puts("flat_set not defined");
#endif
}
