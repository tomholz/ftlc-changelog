extern int g0(int), g1(int), g2(int), g3(int), g4(int), g5(int);
int pick(int x) {
    switch (x) {
        case 0: return g0(x);
        case 1: return g1(x);
        case 2: return g2(x);
        case 3: return g3(x);
        [[likely]] case 4: return g4(x);
        case 5: return g5(x);
    }
    return 0;
}
