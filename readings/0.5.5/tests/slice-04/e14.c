#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#undef strerror_r
int main(void) {
  char b[64] = "";
  char* r = strerror_r(2, b, sizeof b);
  puts(r);
}
