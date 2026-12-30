#include <stdio.h>
#include <pthread.h>
typedef struct { long a[64]; } T3;
static _Atomic T3 g3;
static void* wr(void* p) {
    for (long i = 0; i < 400000; ++i) { T3 t; t.a[0] = t.a[63] = i; g3 = t; }
    return p;
}
int main(void) {
    pthread_t t;
    long bad = 0;
    pthread_create(&t, 0, wr, 0);
    for (long i = 0; i < 400000; ++i) { T3 x = g3; bad += x.a[0] != x.a[63]; }
    pthread_join(t, 0);
    puts(bad ? "torn" : "whole");
}
