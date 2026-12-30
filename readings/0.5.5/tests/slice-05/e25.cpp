#include <cstdio>
struct P { const char* a; int b; };
struct W { int how; explicit W(P p, int k = 1) : how(p.b + k) {} W(int, int) : how(-1) {} };
struct X { W w; X() : w({"x", 4}) {} };
template <class T> struct Y { W w; Y() : w({nullptr, 6}) {} };
int main() { printf("%d %d\n", X().w.how, Y<int>().w.how); }
