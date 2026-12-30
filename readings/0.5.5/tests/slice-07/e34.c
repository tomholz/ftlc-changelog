#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
static char* lo;
static size_t len;
static void* run(void* p) {
    char here;
    *(int*)p = &here >= lo && &here < lo + len;
    return 0;
}
int main(void) {
    len = 1 << 20;
    lo = (char*)aligned_alloc(4096, len);
    pthread_attr_t a;
    pthread_attr_init(&a);
    int rc = pthread_attr_setstack(&a, lo, len), in = -1;
    pthread_t t;
    int c = pthread_create(&t, &a, run, &in);
    pthread_join(t, 0);
    printf("%d %d %d\n", rc, c, in);
    return 0;
}
