#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  char ro[] = "ro", size[] = "size";
  char* const names[] = {ro, size, 0};
  char text[] = "ro,size=12,other", *p = text, *v;
  while (*p) {
    int i = getsubopt(&p, names, &v);
    printf("%d %s\n", i, v ? v : "-");
  }
}
