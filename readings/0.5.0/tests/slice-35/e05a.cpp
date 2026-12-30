#include <cstdio>
#include <functional>
int main() {
  std::function<int(int)> f = [](int x) { return x + 100; };
  std::function<int(int)> g = [](int x) { return x + 200; };
  int r = f((f = g, 1));
  std::printf("%d\n", r);
}
