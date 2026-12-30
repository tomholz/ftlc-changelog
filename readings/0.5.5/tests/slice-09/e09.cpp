#include <cstdio>
#include <stdexcept>
#include <string>
int main() {
  std::string s;
  try {
    s.resize_and_overwrite(s.max_size() + 1, [](char*, std::size_t) { return 0; });
    std::puts("no exception");
  } catch (const std::length_error&) {
    std::puts("length_error");
  } catch (const std::bad_alloc&) {
    std::puts("bad_alloc");
  }
}
