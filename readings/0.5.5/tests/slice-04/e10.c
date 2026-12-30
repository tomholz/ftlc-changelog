#include <stdio.h>
#include <linux/ioctl.h>
int main(void) { printf("%x %x\n", (unsigned)_IO('A', 3), (unsigned)_IOR('A', 4, int)); }
