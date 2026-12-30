#include <pthread.h>
#include <stdio.h>
#ifndef PTHREAD_CANCELED
#error PTHREAD_CANCELED is not a macro
#endif
static void* run(void*) { pthread_exit(PTHREAD_CANCELED); }
int main() {
  pthread_t t; void* r = nullptr;
  pthread_create(&t, nullptr, run, nullptr);
  pthread_join(t, &r);
  printf("%d\n", r == PTHREAD_CANCELED);
}
