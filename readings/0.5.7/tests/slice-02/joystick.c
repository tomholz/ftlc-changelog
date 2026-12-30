#include <stdio.h>
#include <linux/joystick.h>
int main(void) { printf("%d %x %x %x\n", JS_EVENT_BUTTON, (unsigned)JSIOCGAXES, (unsigned)JSIOCGNAME(64), (unsigned)JSIOCGBTNMAP); return 0; }
