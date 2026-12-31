#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
int main(void) {
  void *h = dlopen("libm.so.6", RTLD_NOW);
  const char *m = dlerror();
  printf("%s\n", h ? "loaded" : m ? m : "no message");
  return 0;
}
