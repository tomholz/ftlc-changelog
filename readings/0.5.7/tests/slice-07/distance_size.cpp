#include <iostream>
#include <ranges>
struct R {
  int a[3] = {1, 2, 3};
  int* begin() { return a; }
  int* end() { return a + 3; }
  bool size() const { return true; }
};
int main() {
  R r;
  std::cout << std::ranges::distance(r) << '\n';
}
