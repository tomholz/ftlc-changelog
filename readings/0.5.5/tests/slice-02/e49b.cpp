#include <cstdio>
#include <vector>
struct A { int size = 2; };
struct D : std::vector<int>, A {};
int main() { D d; printf("%d\n", d.A::size); return d.size; }
