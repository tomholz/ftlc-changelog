// A function template that is declared twice and specialised.
#include <cstdio>
template <class T> int f(T t);
template <class T> int f(T t);
template <> int f(int t) { return t + 1; }
template <class T> struct Q { friend int f<T>(T); };
Q<int> q;
int main() { int (*p)(int) = &f<int>; std::printf("%d %d %d\n", f(1), p(2), f<int>(3)); }
