#include <stdio.h>
int main(void) {
    FILE *f = fopen("/proc/self/exe", "rb");
    unsigned char h[18] = {0};
    if (!f || fread(h, 1, sizeof h, f) != sizeof h) return 1;
    fclose(f);
    puts(h[16] == 3 ? "position-independent" : h[16] == 2 ? "fixed address" : "other");
}
