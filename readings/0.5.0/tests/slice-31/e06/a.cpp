// step is small; other, which calls it twice, runs once in a training run of a million steps
#include <cstdio>
struct S { unsigned a, b, c, d; };
void step(S &s, unsigned k) {
    s.a += k; s.b ^= s.a; s.c += s.b << 3; s.d ^= s.c >> 5; s.a += s.d;
    s.b += s.a >> 2; s.c ^= s.b; s.d += k * 7;
}
__attribute__((noinline)) unsigned rare(const int *v, int n, S &s) {
    unsigned r = 0;
    for (int i = 0; i < n; ++i) {
        r += v[i];
        if (v[i] > 1000) { step(s, r); r ^= s.d; }
    }
    return r;
}
__attribute__((noinline)) unsigned other(S &s, unsigned k) { step(s, k); step(s, k + 1); return s.a; }
unsigned (*volatile pr)(const int *, int, S &) = rare;
unsigned (*volatile po)(S &, unsigned) = other;
int main(int argc, char **) {
    static int v[1000];
    for (int i = 0; i < 1000; ++i) v[i] = i * argc;
    S s = {1, 2, 3, 4};
    unsigned r = 0;
    for (int k = 0; k < 1000; ++k) r += pr(v, 1000, s);
    r += po(s, r);
    fprintf(stderr, "%u\n", r);
}
