#include <cstdio>
template <auto F> struct X { static int go(int x) { return F(x); } };
template <class T, auto F> struct Y { static int go(int x) { return F(x) + sizeof(T); } };
using A = X<[]<class T>(T t) { return int(t + 1); }>;
template <class U> struct B : Y<U, []<class T>(T t) { return int(sizeof(T)); }> { X<[]<int N = 2>(int t) { return t < N; }> x; };
template <class U> int f(U u) { return X<[]<class T>(T t) { return int(t + 2); }>::go(u); }
int main() { B<char> b; std::printf("%d %d %d %d\n", A::go(1), b.go(1), b.x.go(1), f(5)); }
