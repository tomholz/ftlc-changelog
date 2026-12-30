#include <stdio.h>
#include "linux/version.h"
#include "linux/types.h"
int main(void) { __u32 v = 7; printf("%d %d\n", (int)v, KERNEL_VERSION(1, 2, 3)); }
