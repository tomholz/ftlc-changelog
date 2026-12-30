#include <cstdio>
template <class T> struct V { static int x; };
template <> int V<int>::x;
int f() { return V<int>::x; }
template <> int V<int>::x = 5;
int main() { std::printf("%d\n", f()); }
