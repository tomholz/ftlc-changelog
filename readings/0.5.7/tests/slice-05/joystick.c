#include <linux/joystick.h>
#include <stdio.h>
int main(void) {
  struct js_event e = {1, 2, JS_EVENT_BUTTON, 3};
  printf("%d %d %d\n", (int)sizeof e, (int)sizeof(struct js_corr), e.number);
}
