__attribute__((cold, noinline)) void bad(int i) { __asm__ volatile("" : : "r"(i)); }
void run(int *a, int *b, long n, int mode) {
    for (long i = 0; i < n; i++) {
        if (a[i] == 77) bad(a[i]);
        if (mode) { a[i] = b[i] * 3; b[i] ^= a[i]; }
        else { b[i] = a[i] + 9; a[i] -= b[i] >> 2; }
    }
}
