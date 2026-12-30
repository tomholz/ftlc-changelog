#include <cstdio>
typedef char T;
template <class X> struct Tm { X a; };
int v = 1;
enum { K = 1 };
int fn(long) { return 1; }
namespace N {
struct U { T t; Tm<char> m; int f() { return v * 10 + K; } };
T one(T) { return 0; }
template <class Q> int call(Q q) { return sizeof(T) + v; }
int f() { return sizeof(T) * 100 + v * 10 + K; }
typedef int T;
template <class X> struct Tm { X a[9]; };
int v = 2;
enum { K = 2 };
int g() { return sizeof(T) * 100 + v * 10 + K; }
}
int main() { std::printf("%d %d %d %d %d\n", (int)sizeof(N::U), N::U().f(), N::f(), N::g(), N::call(1)); }
