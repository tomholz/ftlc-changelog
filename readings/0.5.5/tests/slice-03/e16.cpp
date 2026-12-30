#include <cstdio>
namespace N { int g() { return 1; } }
template <class T> struct A { int f() { return g(); } };
using namespace N;
int main() { std::printf("%d\n", A<int>().f()); }
