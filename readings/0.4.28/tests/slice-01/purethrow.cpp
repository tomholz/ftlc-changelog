#include <cstdio>
__attribute__((pure, noinline)) int check(int x) {
  if (x > 3) throw x;
  return x;
}
int main() {
  volatile int v = 7;
  try {
    check(v);
    std::puts("no exception");
  } catch (int) { std::puts("exception"); }
}
