#include <stdio.h>
int main(void) {
  int i = -1; unsigned u = 7;
  printf("%d", sscanf("0x", "%i", &i));
  printf(" %d", sscanf("0xg", "%x", &u));
  printf(" %d", sscanf("0x12", "%2x", &u));
  printf(" %d %u", i, u);
  printf(" %d", sscanf("0x1f", "%i", &i));
  printf(" %d\n", i);
  return 0;
}
