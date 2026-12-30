extern int f(int), g(int);
int two(int x) {
    switch (x) {
        case 10: case 11: case 12: case 13: case 14: return f(x);
        default: return g(x);
    }
}
int around(int x) {
    switch (x) {
        case -3: case -2: case -1: case 0: case 1: case 2: return f(x);
        default: return g(x);
    }
}
