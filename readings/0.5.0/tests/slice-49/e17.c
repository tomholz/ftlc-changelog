#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
  char line[4096], a[4096], b[4096];
  int n1, n2;
  memset(line, 'x', 4095);
  line[4095] = 0;
  line[2000] = ' ';
  int r = sscanf(line, "%s%n %4000[^y]%n", a, &n1, b, &n2);
  printf("%d %d %d %d %d\n", r, n1, n2, (int)strlen(a), (int)strlen(b));
}
