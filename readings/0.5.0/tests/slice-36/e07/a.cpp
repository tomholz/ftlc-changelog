#include <cstdio>
#include <thread>
volatile int v;
[[gnu::noinline]] void step() { v = v + 1; }
struct S {
  int k = 1;
  ~S() { for (int i = 0; i < 12345; i++) step(); }
};
thread_local S s;
int main() {
  std::thread t([] { s.k = 2; });
  t.join();
  printf("%d\n", v);
}
