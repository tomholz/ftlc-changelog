#include <cstdio>
struct X { template <class T> static int peek(const T& t); };
class Y { int v = 6; friend int X::peek<Y>(const Y&); };
template <class T> int X::peek(const T& t) { return t.v; }
int main() { Y y; std::printf("%d\n", X::peek<Y>(y)); }
