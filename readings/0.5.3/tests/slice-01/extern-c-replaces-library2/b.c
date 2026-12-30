#include <stdio.h>
#include <stdlib.h>
#ifdef __cplusplus
extern "C"
#endif
int other(void) { const char* volatile s = "5"; printf("%d %ld\n", atoi(s), labs(-4)); return 0; }
