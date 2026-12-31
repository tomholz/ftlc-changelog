#include <dlfcn.h>
#include <stdio.h>
typedef void *(*body_t)(void *);
typedef int (*create_t)(unsigned long *, const void *, body_t, void *);
typedef int (*join_t)(unsigned long, void **);
static _Thread_local int mine = 40;
static void *body(void *p) {
  mine += *(int *)p;
  *(int *)p = mine;
  return p;
}
int main(void) {
  void *h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) { puts("not loaded"); return 1; }
  create_t create = (create_t)dlsym(h, "pthread_create");
  join_t join = (join_t)dlsym(h, "pthread_join");
  if (!create || !join) { puts("no names"); return 2; }
  int n = 2;
  unsigned long t;
  void *r = 0;
  if (create(&t, 0, body, &n)) return 3;
  join(t, &r);
  printf("%d %d %d\n", n, mine, r == &n);
  return 0;
}
