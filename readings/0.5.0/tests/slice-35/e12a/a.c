#include <stdio.h>
int hot(int x) { int s = 0; for (int i = 0; i < x; i++) s += i & x; return s; }
int other(int x) {
#ifdef CHANGED
  if (x == 12345) return 3;
#endif
  return x > 3 ? x * 2 : x - 1;
}
int main(void) { printf("%d\n", hot(1000) + other(5)); return 0; }
