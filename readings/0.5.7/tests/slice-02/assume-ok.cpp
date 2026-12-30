#include <cstdio>
static int n;
int f(int x) { [[assume(x > 0 && ++n)]]; [[gnu::assume(x < 100)]]; if (x) [[assume(x != 5)]]; else return 7; return x / 2; }
int main() { printf("%d %d\n", f(8), n); }
