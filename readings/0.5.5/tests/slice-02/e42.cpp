#include <cstdio>
struct M { M() {} M& operator=(const M&) = delete; };
struct B { int v = 0; M m; template <class T> B& operator=(T& o) { v = o.v + 10; return *this; } };
struct S : B { using B::operator=; const int k = 2; template <class T> S& operator=(T&& o) { v = o.v + 30; return *this; } };
template <class T> void put(T& a, T& b) { a = b; }
int main() { S a, b; b.v = 1; put(a, b); B c, d; d.v = 5; put(c, d); printf("%d %d\n", a.v, c.v); }
