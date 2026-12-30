#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t c = PTHREAD_COND_INITIALIZER;
static int cleaned, ready, stop;
static void cleanup(void* p) { (void)p; cleaned = 1; pthread_mutex_unlock(&m); }
static void* waiter(void* p) {
  pthread_mutex_lock(&m);
  pthread_cleanup_push(cleanup, 0);
  ready = 1;
  pthread_cond_broadcast(&c);
  while (!stop) pthread_cond_wait(&c, &m);
  pthread_cleanup_pop(1);
  return p;
}
int main(void) {
  pthread_t t;
  void* r = 0;
  pthread_create(&t, 0, waiter, 0);
  pthread_mutex_lock(&m);
  while (!ready) pthread_cond_wait(&c, &m);
  pthread_mutex_unlock(&m);
  int e = pthread_cancel(t);
  if (e) {
    pthread_mutex_lock(&m);
    stop = 1;
    pthread_cond_broadcast(&c);
    pthread_mutex_unlock(&m);
  }
  pthread_join(t, &r);
  printf("cancel %d, cancelled %d, cleaned %d\n", e, r == (void*)-1, cleaned);
}
