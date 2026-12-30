#include <cstdio>
#include <vector>
struct D : std::vector<int> {};
struct X { int v; };
X make(D::value_type, D::size_type);
int main() { X x(D::value_type, D::size_type); std::printf("%d\n", x(2, 3).v); }
X x(int a, D::size_type b) { return X{a * 10 + (int)b}; }
