extern int f(int);
int code(int e) {
    if (e == -1) return f(3);
    if (e == -2) return f(14);
    if (e == -3) return f(15);
    if (e == -4) return f(92);
    if (e == -5) return f(65);
    if (e == 0) return f(35);
    if (e == 1) return f(89);
    if (e == 2) return f(79);
    if (e == 3) return f(32);
    if (e == 4) return f(38);
    return f(46);
}
