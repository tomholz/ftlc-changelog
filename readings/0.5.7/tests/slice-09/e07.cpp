#include <functional>
#include <cstdio>
struct T {
  int v = 5;
  T* operator&() { return nullptr; }
};
int main() {
  T t;
  std::reference_wrapper<T> w(t);
  std::printf("%d\n", std::addressof(w.get()) == std::addressof(t));
}
