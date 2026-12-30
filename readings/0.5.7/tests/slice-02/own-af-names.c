#include <stdio.h>
#ifdef AF_FILE
#error AF_FILE without a socket header
#endif
enum { AF_FILE = 100, SIOCADDRT = 7 };
int main(void) { printf("%d %d\n", AF_FILE, SIOCADDRT); return 0; }
