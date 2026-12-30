#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
static void* nop(void* p) { return p; }
static int bad;
static void* maker(void* p) {
  pthread_attr_t a;
  pthread_attr_init(&a);
  pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
  for (int i = 0; i < 20000; i++) {
    pthread_t t;
    pthread_create(&t, &a, nop, 0);
    sigset_t s;
    pthread_sigmask(SIG_BLOCK, 0, &s);
    if (sigismember(&s, SIGUSR1)) bad = 1; /* the creator's own mask must be as before */
  }
  return p;
}
int main(void) {
  pthread_t t[4];
  for (int i = 0; i < 4; i++) pthread_create(&t[i], 0, maker, 0);
  for (int i = 0; i < 4; i++) pthread_join(t[i], 0);
  printf("bad %d\n", bad);
}
