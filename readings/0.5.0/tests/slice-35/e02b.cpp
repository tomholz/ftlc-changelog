#include <cstdio>
volatile long long far = (1LL << 32) + 3;
volatile unsigned long long huge = 1ULL << 40;
int main() {
  volatile unsigned one = 1;
  unsigned r = one >> far;
  unsigned s = one << huge;
  (void)r; (void)s;
  std::puts("done");
}
