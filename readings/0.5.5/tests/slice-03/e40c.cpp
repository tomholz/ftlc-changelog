#include <cstdio>
template <class T> int f(int) { return sizeof(T); }
template <int N> int f(int) { static_assert(N > 0); int a[N]; return sizeof a; }
template <class T, int K> struct P { T a[K]; };
template <class T, class U> int g(int) { return 1; }
template <class T, int K> int g(int) { return sizeof(P<T, K>); }
template int f<char>(int);
template int f<3>(int);
template int g<int, char>(int);
template int g<int, 5>(int);
int main() { std::printf("%d %d %d %d\n", f<char>(0), f<3>(0), g<int, char>(0), g<int, 5>(0)); }
