#include <stdio.h>
int main(void) {
  int n = 0;
  while (n < 600 && fopen("/dev/null", "r")) n++;
  printf("%d\n", n);
  return 0;
}
