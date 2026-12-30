// Explicit specialization of a variable template without an initializer.
#include <cstdio>
struct D { int a = 4; };
template <class T> int v = 1;
template <> D v<int>;
int main() { std::printf("%d %d\n", v<char>, v<int>.a); }
