#include <stdio.h>
#include <linux/input.h>
#ifndef KEY_VOLUMEUP
#error KEY_VOLUMEUP is not a macro
#endif
int main(void) {
  printf("%d %d %d %d\n", KEY_ENTER, BTN_LEFT, REL_WHEEL, ABS_MT_SLOT);
  printf("%lx %lx\n", (unsigned long)EVIOCGID, (unsigned long)EVIOCGNAME(64));
}
