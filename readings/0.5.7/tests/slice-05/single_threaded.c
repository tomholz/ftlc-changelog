#include <pthread.h>
#include <stdio.h>
#include <sys/single_threaded.h>
static void* f(void* p) { return p; }
int main(void) {
  int before = __libc_single_threaded;
  pthread_t t;
  pthread_create(&t, 0, f, 0);
  int during = __libc_single_threaded;
  pthread_join(t, 0);
  printf("%d %d\n", before, during);
}
