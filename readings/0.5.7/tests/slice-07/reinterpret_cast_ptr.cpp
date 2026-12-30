#include <iostream>
#include <memory>
struct A { int a = 1; };
struct B { int b = 2; };
struct C : A, B {};
int main() {
  auto c = std::make_shared<C>();
  auto p = std::reinterpret_pointer_cast<B>(c);
  std::cout << (static_cast<void*>(p.get()) == static_cast<void*>(c.get())) << p->b;
  auto q = std::reinterpret_pointer_cast<B>(std::move(c));
  std::cout << q->b << ' ' << (c == nullptr) << q.use_count() << '\n';
}
