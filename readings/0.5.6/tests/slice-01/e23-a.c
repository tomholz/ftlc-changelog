#include <stdio.h>
static volatile signed char tab[64];
__attribute__((noinline)) int get(unsigned long i) { return tab[i]; }
__attribute__((noinline)) long widen(int a, int b) { int q = a / b; return q; }
int main(int argc, char** argv) {
    FILE* f = fopen(argv[0], "rb");
    int a = 0, b = 0, d = 0, c, ext = 0, sib = 0;
    while (f && (c = fgetc(f)) != EOF) {
        ext += a == 0x48 && b == 0x63 && c == 0xC0;
        sib += d == 0x0F && a == 0xBE && (b & 0xC7) == 0x04 && (c & 0xC7) == 0x05 && c != 0x25;
        d = a, a = b, b = c;
    }
    printf("%d %ld %d long sign extension %s, scaled index without base %s\n", f != 0, widen(argc * 9, 3), get(argc), ext ? "present" : "absent", sib ? "present" : "absent");
}
