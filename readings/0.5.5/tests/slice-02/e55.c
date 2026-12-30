#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
static void *run(void *p) { for (;;) { pthread_testcancel(); usleep(1000); } return p; }
int main(void) { pthread_t t; void *r = 0; pthread_create(&t, 0, run, 0); pthread_cancel(t); pthread_join(t, &r); printf("%d\n", r == PTHREAD_CANCELED); return 0; }
