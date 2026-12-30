#include <stdio.h>
#include <linux/hidraw.h>
int main(void) {
  printf("%lx %lx %d\n", (unsigned long)HIDIOCGRDESCSIZE, (unsigned long)HIDIOCGFEATURE(8), HID_MAX_DESCRIPTOR_SIZE);
}
