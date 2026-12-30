#include <stdio.h>
int main(void) {
#ifdef __PIC__
    printf("PIC %d %d\n", __PIC__, __pic__);
#else
    printf("no PIC\n");
#endif
#ifdef __PIE__
    printf("PIE %d %d\n", __PIE__, __pie__);
#else
    printf("no PIE\n");
#endif
    return 0;
}
