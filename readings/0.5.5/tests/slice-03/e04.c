#include <stdio.h>
int f(int x) {
    switch (x) {
    case (int)(-((__int128)1 << 100) >> 98): return 1;
    case (int)__real__(3.0 + 4.0i): return 2;
    default: return 0;
    }
}
int main(void) { printf("%d %d %d\n", f(-4), f(3), f(0)); }
