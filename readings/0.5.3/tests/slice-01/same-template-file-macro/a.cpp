#include <cstdio>
template <class T> struct Log { int at() { return __FILE__[0] ? sizeof(T) : 0; } };
template <class T> int line(T) { return __FILE__[0] ? 1 : 0; }
int other();
int main() { std::printf("%d %d %d\n", Log<int>().at(), line(1), other()); }
