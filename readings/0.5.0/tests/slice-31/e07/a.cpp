// three functions that call each other in a ring, hot in the training run
#include <cstdio>
unsigned second(unsigned n, unsigned a, const unsigned *t);
unsigned third(unsigned n, unsigned a, const unsigned *t);
unsigned first(unsigned n, unsigned a, const unsigned *t) {
    if (n < 2) return a;
    a ^= t[0] + n; a *= 31; a += n >> 3; a ^= a << 7; a += t[1]; a ^= a >> 9; a *= 17; a -= n << 2;
    a ^= t[2]; a += a << 5; a ^= a >> 11; a *= 13; a += n >> 5; a ^= a << 3; a -= t[3]; a ^= a >> 2;
    return second(n - 1, a, t) + second(n - 2, a + 1, t);
}
unsigned second(unsigned n, unsigned a, const unsigned *t) {
    if (n < 2) return a + 1;
    a ^= t[4] + n; a *= 37; a += n >> 7; a ^= a << 6; a += t[5]; a ^= a >> 8; a *= 19; a -= n << 4;
    a ^= t[6]; a += a << 4; a ^= a >> 6; a *= 23; a += n >> 2; a ^= a << 5; a -= t[7]; a ^= a >> 3;
    return third(n - 1, a, t) ^ third(n - 2, a + 3, t);
}
unsigned third(unsigned n, unsigned a, const unsigned *t) {
    if (n < 2) return a + 2;
    a ^= t[3] + n; a *= 41; a += n >> 6; a ^= a << 4; a += t[2]; a ^= a >> 7; a *= 11; a -= n << 3;
    a ^= t[5]; a += a << 2; a ^= a >> 5; a *= 29; a += n >> 1; a ^= a << 8; a -= t[1]; a ^= a >> 4;
    return first(n - 1, a, t) - first(n - 2, a + 5, t);
}
int main(int argc, char **) {
    unsigned t[8] = {1, 2, 3, 4, 5, 6, 7, unsigned(argc)};
    fprintf(stderr, "%u\n", first(24 + argc, 1, t));
}
