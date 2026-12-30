void hot(int* p) { __builtin_prefetch(p, 1, 3); }
__attribute__((target("prfchw"))) void hotw(int* p) { __builtin_prefetch(p, 1, 3); }
void rd(int* p) { __builtin_prefetch(p, 0, 3); }
