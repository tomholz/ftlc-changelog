#include <stdio.h>
#ifdef __cplusplus
extern "C"
#endif
int atoi(const char*);
int main(void) { const char* volatile s = "5"; printf("%d\n", atoi(s)); return 0; }
