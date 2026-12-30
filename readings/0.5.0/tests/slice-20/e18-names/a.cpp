#include <cstdio>
#include <immintrin.h>
#include <alloca.h>
#include <pthread.h>
#include <setjmp.h>
#ifdef _CMP_EQ_OQ
#include "x.h"
#endif
#if !defined(_MM_SHUFFLE) || !defined(alloca) || !defined(pthread_cleanup_push) || !defined(_mm_slli_si128)
#include "missing.h"
#endif
int main() { std::printf("%d\n", FROM_X); }
