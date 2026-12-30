#include <stdio.h>
#include <sys/param.h>
#include <sys/stat.h>
int main(void) {
#if !defined NOFILE || !defined MAXHOSTNAMELEN || !defined ACCESSPERMS || !defined ALLPERMS || !defined DEFFILEMODE
#error a name is missing
#endif
    printf("%d %d %o %o %o\n", NOFILE, MAXHOSTNAMELEN, ACCESSPERMS, ALLPERMS, DEFFILEMODE); return 0; }
