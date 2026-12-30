#include <stdatomic.h>
int a, b;
int f(void) { __atomic_store_n(&a, 1, __ATOMIC_RELAXED); __atomic_thread_fence(__ATOMIC_SEQ_CST); return __atomic_load_n(&b, __ATOMIC_RELAXED); }
