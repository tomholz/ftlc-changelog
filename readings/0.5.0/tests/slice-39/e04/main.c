#include <stdio.h>
void tally(const unsigned char *, int, int *);
int main(void) {
    static const unsigned char text[] = "one, two.\tthree\nfour, five.\n\n x";
    int r[3];
    tally(text, (int)sizeof text - 1, r);
    printf("%d %d %d\n", r[0], r[1], r[2]);
}
