#include <stdio.h>
#ifdef __cplusplus
extern "C"
#endif
int g(void);
int main(void) { printf("%d\n", g()); return 0; }
