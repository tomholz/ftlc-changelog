#include <cstdio>
int g = 3, h = 4, k = 0;
int one() { return ++k; }
int main(int c, char**) { (c ? (one(), g) : (one(), h)) = 5; int& r = c > 5 ? (one(), g) : (one(), h); r = 9; printf("%d %d %d\n", g, h, k); }
