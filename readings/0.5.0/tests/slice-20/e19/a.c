int f(int a[restrict], int b[restrict]) { a[0] = 1; b[0] = 2; return a[0]; }
