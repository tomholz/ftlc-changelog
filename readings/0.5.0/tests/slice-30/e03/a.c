int count(int *a, int *b, long n) {
    int c = 0;
    for (long i = 0; i < n; i++) {
        int v = a[i], w = b[i];
        if (w < 0) return c;
        if (v == 11) a[i] = v;
        else if (v == 22) {
            c += w;
            b[i] = w;
        }
    }
    return c;
}
