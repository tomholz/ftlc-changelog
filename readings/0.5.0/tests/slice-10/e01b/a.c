int left[64], right[64], other[64];
int f(const int *ix, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s += left[ix[i]] + right[ix[i]] * other[ix[i]];
    return s;
}
