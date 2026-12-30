extern int f(int), g(int), h(int), k(int), m(int), q(int);
int pick(int x, int y) {
    switch (__builtin_expect(x, 9)) {
        case 0: return f(y) + 1;
        case 1: return g(y + 1) * 2;
        case 2: return h(y + 2) + 3;
        case 3: return k(y + 3) * 4;
        case 4: return m(y + 4) + 5;
        case 5: return f(y + 5) * 6;
        case 6: return g(y + 6) + 7;
        case 7: return k(y + 8) + 7;
        case 8: return m(y + 9) + 8;
        case 9: return q(y + 7) * 8;
        default: return 0;
    }
}
int attr(int x, int y) {
    switch (x) {
        case 0: return f(y) + 1;
        case 1: return g(y + 1) * 2;
        case 2: return h(y + 2) + 3;
        case 3: return k(y + 3) * 4;
        case 4: return m(y + 4) + 5;
        case 5: return f(y + 5) * 6;
        case 6: return g(y + 6) + 7;
        case 7: return k(y + 8) + 7;
        case 8: return m(y + 9) + 8;
        [[likely]] case 9: return q(y + 7) * 8;
        default: return 0;
    }
}
