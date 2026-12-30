extern int f(int), g(int);
int pick(unsigned x, int y) {
    switch (x) {
        case 0: return f(y) + 1;
        case 1: return g(y + 1) * 2;
        case 2: return f(y + 2) + 3;
        case 3: return g(y + 3) * 4;
        case 4: return f(y + 4) + 5;
        case 5: return g(y + 5) * 6;
        case 6: return f(y + 6) + 7;
        case 7: return g(y + 8) + 7;
        default: __builtin_unreachable();
    }
}
