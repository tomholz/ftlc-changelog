#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
typedef int *(*where_t)(void);
typedef long (*to_long_t)(const char *, char **, int);
static where_t where;
static to_long_t to_long;
static int in_thread;
static void *body(void *p) {
  *where() = 0;
  to_long("999999999999999999999999", 0, 10);
  in_thread = *where();
  return where() == p ? 0 : p;
}
int main(void) {
  void *h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) { puts("not loaded"); return 1; }
  where = (where_t)dlsym(h, "__errno_location");
  to_long = (to_long_t)dlsym(h, "strtol");
  *where() = 0;
  pthread_t t;
  void *r = 0;
  if (pthread_create(&t, 0, body, where())) return 2;
  pthread_join(t, &r);
  printf("library errno in the thread: %d, in main: %d, separate: %d\n", in_thread, *where(), r != 0);
  return 0;
}
