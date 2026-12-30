long f(long c, long* o) {
    long a, b;
    if (c > 3) a = 0x123456789abcL, b = 0x3456789abcdeL;
    else a = 0x23456789abcdL, b = 0x456789abcdefL;
    *o = a;
    return b;
}
