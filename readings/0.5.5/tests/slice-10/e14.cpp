#include <iostream>
#include <memory>
struct Null { operator std::nullptr_t() const { return nullptr; } };
std::unique_ptr<int> zero() { return 0; }
std::unique_ptr<int[]> zeros() { return 0; }
int main() {
  std::unique_ptr<int> p = zero();
  std::unique_ptr<int[]> q = zeros();
  std::cout << !p << !q << "\n";
}
