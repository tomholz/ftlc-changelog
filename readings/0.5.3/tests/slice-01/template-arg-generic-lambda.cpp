#include <cstdio>
template <auto F> struct X { static int go(int x) { return F(x); } };
template <int N, auto F> struct Y { static int go(int x) { return F(x) + N; } };
int main() { std::printf("%d %d\n", X<[]<class T>(T t) { return int(t + 1); }>::go(1), Y<3, []<class T>(T t) { return int(sizeof(T)); }>::go(1)); }
