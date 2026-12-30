#include <stdio.h>
#include <sys/ioctl.h>
#include <net/if.h>
int main(void) { printf("%d %d %x %x\n", IFF_UP, IFF_RUNNING, SIOCGIFFLAGS, SIOCGIFADDR); }
