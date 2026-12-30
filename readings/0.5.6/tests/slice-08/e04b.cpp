#include <memory>
#include <new>
#include <cstdio>
namespace app {
int gone = 0;
struct Box { ~Box() { ++gone; } };
template <class T> void destroy_at(T* p) { gone += 100; p->~T(); }
}
int main() {
  alignas(app::Box) unsigned char raw[4 * sizeof(app::Box)];
  app::Box* b = reinterpret_cast<app::Box*>(raw);
  for (int i = 0; i < 4; ++i) ::new ((void*)(b + i)) app::Box();
  std::destroy(b, b + 2);
  std::destroy_n(b + 2, 2);
  std::printf("%d\n", app::gone);
}
