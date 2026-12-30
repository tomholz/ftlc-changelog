typedef struct { int v; } util;
#ifdef __cplusplus
extern "C"
#endif
int two(void) { util u = {2}; return u.v; }
