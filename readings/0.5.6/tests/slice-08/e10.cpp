#include <vector>
#include <cstdio>
#include <sys/resource.h>
struct T { T* self; int a[64]; T(int k) : self(this) { if (k < 0) throw 1; a[0] = k; }
  T(const T& o) : self(this) { a[0] = o.a[0]; } T(T&& o) noexcept : self(this) { a[0] = o.a[0]; } ~T() { self = nullptr; } };
long peak() { rusage r; getrusage(RUSAGE_SELF, &r); return r.ru_maxrss; }
int main() {
  std::vector<T> v; v.reserve(4);
  for (int i = 0; i < 4; ++i) v.emplace_back(i);
  auto run = [&](int n) { for (int i = 0; i < n; ++i) try { v.emplace_back(-1); } catch (int) {} };
  run(100);
  long a = peak();
  run(20000);
  std::printf("%s %d\n", peak() > a + 10000 ? "grows" : "steady", (int)v.size());
}
