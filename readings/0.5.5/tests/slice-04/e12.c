#include <stdio.h>
#ifndef __FTLC_MAJOR__
#define __FTLC_MAJOR__ -1
#define __FTLC_MINOR__ -1
#define __FTLC_PATCHLEVEL__ -1
#endif
int main(void) {
  printf("%d.%d.%d\n", __FTLC_MAJOR__, __FTLC_MINOR__, __FTLC_PATCHLEVEL__);
#ifdef __FTLC__
  puts(__VERSION__);
#endif
}
