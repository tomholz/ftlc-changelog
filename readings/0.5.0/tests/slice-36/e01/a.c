#include <stdio.h>
__attribute__((noinline)) int work(int n) {
  int s = 0;
  for (int i = 0; i < n; i++) s += (i % 3 == 0) ? i : 1;
  return s;
}
#ifdef CHANGED
__attribute__((noinline)) int extra(int n) { return n > 5 ? n * 2 : n - 1; }
#else
__attribute__((noinline)) int extra(int n) { return n + 7; }
#endif
int main(void) {
  printf("%d\n", work(1000) + extra(3) * 0);
  return 0;
}
