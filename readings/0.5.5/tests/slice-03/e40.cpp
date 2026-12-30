#include <cstdio>
template <class T> int f(int) { return 1; }
template <int N> int f(int) { return 2; }
template int f<int>(int);
template int f<3>(int);
int main() { std::printf("%d %d\n", f<int>(0), f<3>(0)); }
