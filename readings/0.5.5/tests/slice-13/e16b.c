#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
static atomic_int go;
static void* loop(void* p) {
  while (!go) {}
  for (int i = 0; i < 3; i++) pthread_testcancel();
  return p;
}
int main(void) {
  pthread_t t;
  void* r = 0;
  pthread_create(&t, 0, loop, 0);
  int e = pthread_cancel(t);
  go = 1;
  pthread_join(t, &r);
  printf("cancel %d, cancelled %d\n", e, r == (void*)-1);
}
