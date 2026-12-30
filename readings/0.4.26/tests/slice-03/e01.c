#include <stdio.h>
int main(void) {
  double d = -1; int i = -1; char c = '-';
  printf("%d", sscanf("1e", "%lf", &d));
  printf(" %d", sscanf("2e+ 5", "%lf", &d));
  printf(" %d", sscanf("0x", "%lf", &d));
  printf(" %d", sscanf("0x7", "%2lf", &d));
  printf(" %d", sscanf("3e5z", "%2lf%c", &d, &c));
  printf(" %d", sscanf("1.5e2", "%lf", &d));
  printf(" %g\n", d);
  (void)i;
  return 0;
}
