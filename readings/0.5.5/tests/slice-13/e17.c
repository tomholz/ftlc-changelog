#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define N (256 * 1024)
static char* mem;
static void* f(void* p) {
  char x;
  char* volatile q = &x;
  pthread_attr_t a;
  void* base;
  size_t n;
  printf("on the given stack: %d\n", q >= mem && q < mem + N);
  pthread_getattr_np(pthread_self(), &a);
  pthread_attr_getstack(&a, &base, &n);
  printf("reported: %d %d\n", base == (void*)mem, n == N);
  return p;
}
int main(void) {
  pthread_attr_t a;
  pthread_t t;
  mem = (char*)aligned_alloc(4096, N);
  pthread_attr_init(&a);
  printf("%d\n", pthread_attr_setstack(&a, mem, N));
  printf("%d\n", pthread_create(&t, &a, f, 0));
  pthread_join(t, 0);
}
