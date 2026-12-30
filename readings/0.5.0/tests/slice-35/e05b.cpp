#include <cstdio>
#include <functional>
std::function<int(int, int)> f = [](int a, int b) { return a * 10 + b; };
int trace(int n) { std::printf("arg %d\n", n); return n; }
std::function<int(int, int)> &callee() { std::puts("callee"); return f; }
int main() {
  int r = callee()(trace(1), trace(2));
  std::printf("%d\n", r);
}
