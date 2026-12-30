// work is called from several functions; the training run spends nearly all its time in the call in drive
#include <cstdio>
#include <cstdlib>
unsigned work(unsigned a, unsigned b, const unsigned *t) {
    for (int k = 0; k < 2; ++k) {
        a ^= t[0] + b; a *= 31; a += b >> 3; a ^= a << 7; a += t[1]; a ^= a >> 9; a *= 17; a -= b << 2;
        a ^= t[2]; a += a << 5; a ^= a >> 11; a *= 13; a += b >> 5; a ^= a << 3; a -= t[3]; a ^= a >> 2;
        a ^= t[4] + b; a *= 37; a += b >> 7; a ^= a << 6; a += t[5]; a ^= a >> 8; a *= 19; a -= b << 4;
        a ^= t[6] + b; a *= 41; a += b >> 9; a ^= a << 4; a += t[7]; a ^= a >> 6; a *= 23; a -= b << 6;
        a ^= t[1] + b; a *= 43; a += b >> 2; a ^= a << 5; a += t[3]; a ^= a >> 7; a *= 29; a -= b << 5;
    }
    return a;
}
unsigned one(unsigned x, const unsigned *t) { return work(x, 1, t) + 1; }
unsigned two(unsigned x, const unsigned *t) { return work(x, x, t) + 2; }
__attribute__((noinline)) unsigned drive(int n, unsigned s, const unsigned *t) {
    for (int i = 0; i < n; ++i) {
        if (s & 1) s = work(s, i, t);
        else s += 3;
    }
    return s;
}
unsigned (*volatile p1)(unsigned, const unsigned *) = one;
unsigned (*volatile p2)(unsigned, const unsigned *) = two;
unsigned (*volatile pd)(int, unsigned, const unsigned *) = drive;
int main(int argc, char **) {
    unsigned t[8] = {1, 2, 3, 4, 5, 6, 7, unsigned(argc)};
    unsigned s = pd(1000000, 1, t);
    if (s == 12345) s = p1(s, t) + p2(s, t);
    fprintf(stderr, "%u\n", s);
}
