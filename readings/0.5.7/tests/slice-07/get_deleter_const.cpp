#include <iostream>
#include <memory>
struct D { void operator()(int* p) const { delete p; } };
int main() {
  std::shared_ptr<int> p(new int, D{});
  std::cout << (std::get_deleter<const D>(p) != nullptr) << (std::get_deleter<D>(p) != nullptr) << '\n';
}
