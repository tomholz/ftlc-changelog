#include <cstdio>
template <class T> struct Box { T v; };
template <class T> struct Pair { T a, b; };
int other();
int main() { Box<int> b{1}; Pair<int> p{2, 3}; std::printf("%d %d %d\n", b.v, p.b, other()); }
