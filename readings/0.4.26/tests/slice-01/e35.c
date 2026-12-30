#include <stdio.h>
int calls;
int count(void) { ++calls; return 3; }
int main(void) {
    int buf[24];
    for (int i = 0; i < 24; ++i) buf[i] = i;
    int (*q)[3] = (int (*)[count()])buf;
    int c1 = calls;
    int r = ((int (*)[count()])buf)[2][1];
    printf("%d %d %d %d\n", q[1][0], c1, r, calls);
}
