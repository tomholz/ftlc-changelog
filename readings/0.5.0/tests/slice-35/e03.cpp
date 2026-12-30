#include <cstdio>
struct S {
  int seen = 0;
  __attribute__((nonnull(2))) void set(int *p, int *q) { seen = (q != nullptr) + 1; (void)p; }
};
int *volatile none = nullptr;
int main() {
  int x = 0;
  S s;
  s.set(&x, none);
  std::puts("second is null: done");
  std::fflush(stdout);
  s.set(none, &x);
  std::puts("first is null: done");
}
