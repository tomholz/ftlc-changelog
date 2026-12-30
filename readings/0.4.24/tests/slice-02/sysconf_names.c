#include <stdio.h>
#include <unistd.h>
int main(void) { printf("%ld %ld %ld\n", sysconf(69), sysconf(70), sysconf(173)); }
