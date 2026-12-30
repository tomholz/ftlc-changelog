#include <cstdio>
template <class... T> int f(T... t) {
  auto l = [](auto a, void (*...g)(T), auto b) { return a * 10 + b + (int)sizeof...(g); };
  return l(1, ((void (*)(T)) nullptr)..., 5);
}
int main() { printf("%d\n", f(2, 3)); }
