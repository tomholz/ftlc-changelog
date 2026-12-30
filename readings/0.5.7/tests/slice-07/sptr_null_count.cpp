#include <iostream>
#include <memory>
int main() {
  std::shared_ptr<int> a(static_cast<int*>(nullptr));
  std::cout << a.use_count() << '\n';
}
