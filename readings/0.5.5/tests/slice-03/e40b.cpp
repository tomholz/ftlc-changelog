#include <cstdio>
namespace N {
template <class T> int f(int) { return 1; }
template <int N> int f(int) { return 2; }
}
template int N::f<int>(int);
template int N::f<3>(int);
struct S { template <class T> int m(int) { return 3; } template <int K> int m(int) { return 4; } };
template int S::m<int>(int);
template int S::m<5>(int);
int main() { S s; std::printf("%d %d %d %d\n", N::f<int>(0), N::f<3>(0), s.m<int>(0), s.m<5>(0)); }
