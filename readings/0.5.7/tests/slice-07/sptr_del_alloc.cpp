#include <iostream>
#include <memory>
struct A { int x = 0; };
struct B : A { int y = 5; };
struct D {
  D() = default;
  D(D&&) = default;
  void operator()(B* p) const { std::cout << 'B' << p->y; delete p; }
  void operator()(std::nullptr_t) const { std::cout << 'N'; }
};
int main() {
  { std::shared_ptr<A> p(new B, D{}, std::allocator<int>{}); }
  { std::shared_ptr<A> p(nullptr, D{}, std::allocator<int>{}); }
  std::cout << '\n';
}
