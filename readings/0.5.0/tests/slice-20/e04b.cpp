#include <cstdio>
template <class T> int v = 1;
template <class T> int v<T*> = 2;
struct Q { template <class T> static int f(T) { return 1; } template <> int f(char) { return 2; } template <class T> int operator()(T) { return 3; } template <> int operator()<long>(long) { return 4; } };
int main() { std::printf("%d %d %d\n", Q::f('a'), Q{}(1), Q{}(1L)); }
