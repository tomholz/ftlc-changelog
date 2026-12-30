#include <limits.h>
#include <stdio.h>
#include <sysexits.h>
int main(void) { printf("%d %d %d %d\n", _POSIX_PIPE_BUF, EX_USAGE, EX_SOFTWARE, EX__MAX); return 0; }
