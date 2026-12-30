#include <cstdio>
template <class T> int h(T) { return 1; }
template <class T> struct Lazy { friend int h<>(T); using type = int; };
template <class T> typename Lazy<T>::type f(T) { return 1; }
template <class T> typename Lazy<T *>::type f(T *) { return 20; }
template <class T> typename Lazy<T **>::type f(T *, int) { return 21; }
template <> int f(int *) { return 40; }
template <> int f(double) { return 60; }
template <> int f(char *, int) { return 70; }
int main() { int i = 0; char c = 0; std::printf("%d %d %d %d\n", f(&i), f(1.0), f(&c, 1), f('a')); }
