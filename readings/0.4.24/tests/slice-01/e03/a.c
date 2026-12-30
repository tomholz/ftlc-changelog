int g(char *p);
int f(int n) { char b[20000]; b[n] = 1; return g(b) + b[0]; }
