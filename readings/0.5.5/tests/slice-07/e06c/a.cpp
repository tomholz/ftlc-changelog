#include <cstdio>
template <class T> int f();
int g();
int main() { std::printf("%d %d\n", f<int>(), g()); }
