#include <functional>
#include <cstdio>
int g = 9;
struct S {
  operator int&() && { return g; }
};
int main() {
  std::reference_wrapper<int> w(S{});
  std::printf("%d\n", w.get());
}
