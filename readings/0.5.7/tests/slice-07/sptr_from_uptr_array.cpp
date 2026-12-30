#include <iostream>
#include <memory>
#include <type_traits>
struct D { void operator()(int* p) const { delete[] p; } };
int main() {
  using U = std::unique_ptr<int[], D>;
  std::cout << std::is_constructible_v<std::shared_ptr<int>, U> << std::is_assignable_v<std::shared_ptr<int>&, U>
            << std::is_constructible_v<std::shared_ptr<int[]>, U> << '\n';
}
