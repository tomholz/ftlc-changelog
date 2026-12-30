#include <stdio.h>
int main(void) {
#ifdef __PIC__
    puts("PIC macro");
#else
    puts("no PIC macro");
#endif
}
