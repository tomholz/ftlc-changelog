#pragma once
#include <math.h>
#include <inttypes.h>
#include <pthread.h>
#include <alloca.h>
#include <immintrin.h>
inline int a() {
    return 0
#ifdef M_PI
        + 1
#endif
        ;
}
inline int b() {
    return 0
#ifdef PRId64
        + 1
#endif
        ;
}
inline int c() {
    return 0
#ifdef SCNu32
        + 1
#endif
        ;
}
inline int d() {
    return 0
#ifdef pthread_cleanup_push
        + 1
#endif
        ;
}
inline int e() {
    return 0
#ifdef alloca
        + 1
#endif
        ;
}
inline int f() {
    return 0
#ifdef _MM_SHUFFLE
        + 1
#endif
        ;
}
