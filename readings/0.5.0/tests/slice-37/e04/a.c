/* A loop around a switch whose arms set the next state to a constant. */
int run(const unsigned char *s, int n) {
    int state = 0, total = 0;
    for (int i = 0; i < n; i++) {
        int c = s[i];
        switch (state) {
            case 0: total += c; state = 1; break;
            case 1: total ^= c; state = 2; break;
            case 2: total -= c * 3; state = 3; break;
            case 3: total += c * 5; state = 4; break;
            case 4: total ^= c << 2; state = 5; break;
            case 5: total -= c; state = 0; break;
        }
    }
    return total;
}
#ifdef RUN
#include <stdio.h>
int main(void) { printf("%d\n", run((const unsigned char *)"state machine test", 18)); }
#endif
