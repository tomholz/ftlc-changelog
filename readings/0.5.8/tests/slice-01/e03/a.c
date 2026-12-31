#include <dlfcn.h>
#include <stdio.h>
int main(void) {
  void* h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) return puts("dlopen failed"), 1;
  int (*print)(char*, size_t, const char*, ...) = (int (*)(char*, size_t, const char*, ...))dlsym(h, "snprintf");
  char b[80];
  int n = print(b, sizeof b, "%d %s %.2f %d %d %d", 7, "x", 1.5, 8, 9, 10);
  printf("%s (%d)\n", b, n);
}
