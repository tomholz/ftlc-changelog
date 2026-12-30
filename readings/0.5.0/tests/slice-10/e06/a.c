__attribute__((cold)) int f(const int *p, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s = s * 31 + (p[i] ^ s >> 3);
    return s;
}
