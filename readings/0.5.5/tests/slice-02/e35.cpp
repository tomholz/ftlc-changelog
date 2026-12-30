#include <cstdio>
#include <string>
int next() { static int n = 0; return ++n; }
struct P { int a; std::string s; };
struct C { int v; C(int x) : v(x) {} C(const C& o) : v(o.v + 100) {} C& operator=(const C&) { v = -1; return *this; } };
struct H { int a; int b; H& operator=(const H&) { a = -5; return *this; } };
H hs[2] = {{next(), 2}, {next(), 3}};
H one = {next(), 9};
H mk() { return {next(), 4}; }
H ar[2] = {mk(), {1, next()}};
int main() { printf("%d %d %d %d %d\n", hs[0].a, hs[1].b, one.a, ar[0].a, ar[1].b); }
