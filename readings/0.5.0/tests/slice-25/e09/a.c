int f(int n, int k, const int a[static 4]) {
    int s = 0;
    for (int i = 0; i < n; i++)
        if (i & k) s += a[2];
    return s;
}
