#include <stdio.h>
#include <stddef.h>
#include <string.h>
static _Alignas(16) char pool[1 << 20];
static size_t used;
static void* my_malloc(size_t n) {
  void* p = pool + used;
  used += (n + 15) & ~(size_t)15;
  return p;
}
static void my_free(void* p) { (void)p; }
void* malloc(size_t n) __attribute__((alias("my_malloc")));
void free(void* p) __attribute__((alias("my_free")));
int main(void) {
  char* volatile src = "hello";
  char* s = strdup(src);
  printf("%s %d\n", s, s >= pool && s < pool + sizeof pool);
}
