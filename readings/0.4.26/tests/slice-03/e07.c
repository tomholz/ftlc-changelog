#include <stdio.h>
#include <sys/personality.h>
int main(void) {
  printf("%d\n", personality(0xffffffffUL) != -1);
  return 0;
}
