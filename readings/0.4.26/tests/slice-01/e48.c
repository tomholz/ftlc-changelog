#include <stdio.h>
#include <sys/ioctl.h>
#define MY _IOWR('k', 7, long)
int main(void) { printf("%x %x %x %d %d\n", (unsigned)MY, (unsigned)_IO('a', 1), (unsigned)_IOR('a', 2, int), (int)_IOC_NR(MY), (int)_IOC_SIZE(MY)); }
