#include <cstdio>
template <class T> struct Box { T v; };
template <class T> int get(T) { return 1; }
namespace K { const int k = 1; }
int other();
int main() { Box<int> b{1}; std::printf("%d %d\n", b.v + get(0) + K::k, other()); }
