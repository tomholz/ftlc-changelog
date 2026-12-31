#include <dlfcn.h>
#include <cstdio>
#include <functional>
#include <thread>
int main() {
  void* h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) return std::puts("dlopen failed"), 1;
  std::function<int(int)> f = reinterpret_cast<int (*)(int)>(dlsym(h, "abs"));
  int a = 0;
  std::thread t([&] { a = f(-3); });
  t.join();
  auto six = reinterpret_cast<int (*)(char*, unsigned long, const char*, int, int, int, int)>(dlsym(h, "snprintf"));
  char b[40];
  six(b, sizeof b, "%d%d%d%d", 1, 2, 3, 4);
  std::printf("%d %s\n", a, b);
}
