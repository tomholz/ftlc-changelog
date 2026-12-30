int f(int a[static 4]) { return a == 0 ? 1 : 2; }
int g(int n, int k, int a[static 4]) { int s = 0; for (int i = 0; i < n; i++) if (i != k) s += a[2] ^ i; return s; }
