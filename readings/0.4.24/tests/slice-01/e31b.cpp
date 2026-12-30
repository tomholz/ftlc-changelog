#include <cstdio>
struct A {};
struct B : A {};
struct C : B {};
template <class T, class U> struct R { int id; };
struct P { int v; };
bool operator==(const P &, long) { return false; }
bool operator==(const P &, double) { return false; }
bool operator==(int, const P &) { return true; }
int main() { std::printf("%d\n", int(P{1} == 1)); }
