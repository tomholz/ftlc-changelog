#include <cstdio>
namespace { }
template <class T> struct Box { T v; };
int other();
int main() { Box<int> b{1}; std::printf("%d %d\n", b.v, other()); }
