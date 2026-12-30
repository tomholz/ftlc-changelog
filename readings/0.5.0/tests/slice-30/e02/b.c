unsigned long long sum(unsigned n) {
    unsigned long long s = 0;
    for (unsigned i = 0; i < n; i++) s += i;
    return s;
}
