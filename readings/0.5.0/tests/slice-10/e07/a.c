int g0(int), g1(int), g2(int), g3(int), g4(int), g5(int);
static int never(int x) { if (x > -5) __builtin_unreachable(); return x; }
int f(int k, int x) {
    switch (k) {
    case 0: return g0(x) + 1; case 1: return g1(x) * 3; case 2: return g2(x) - 7;
    case 3: return g3(x) ^ 9; case 4: return g4(x) | 2; case 5: return g5(x) & 12;
    default: return never(k & 3);
    }
}
