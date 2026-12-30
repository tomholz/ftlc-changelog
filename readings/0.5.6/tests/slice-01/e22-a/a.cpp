struct W { int v; template <class T> W(T t) : v(int(t) + 1) {} };
int from_a() { W w(2.5); return w.v; }
#include <cstdio>
int from_b();
int main() { std::printf("%d %d\n", from_a(), from_b()); }
