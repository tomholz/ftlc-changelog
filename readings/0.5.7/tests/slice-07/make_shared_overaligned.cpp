#include <iostream>
#include <memory>
struct alignas(64) O {
  int v = 0;
  O() { std::cout << 'd'; }
  O(const O& o) : v(o.v) { std::cout << 'c'; }
  O& operator=(const O& o) { v = o.v; std::cout << '='; return *this; }
};
int main() {
  O o;
  auto p = std::make_shared<O[]>(2, o);
  std::cout << ' ' << (reinterpret_cast<std::uintptr_t>(p.get()) % 64) << '\n';
}
