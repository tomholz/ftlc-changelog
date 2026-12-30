#include <cstdio>
namespace a { struct X { int v; }; template <class T> int operator+(X x, T t) { return x.v + (int)t; } }
namespace b { struct Y { int v; }; template <class T> int operator+(Y y, T t) { return y.v * (int)t; } using a::operator+; }
int main() { using b::operator+; printf("%d %d\n", b::operator+(a::X{1}, 2), b::operator+(b::Y{3}, 4)); }
