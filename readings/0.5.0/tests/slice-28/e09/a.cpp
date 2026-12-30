#include <cstdio>
template <class T> int f(T, int);
template <class T> int f(T, long) { return 2; }
int main() { std::printf("%d\n", f(1, 1)); }
