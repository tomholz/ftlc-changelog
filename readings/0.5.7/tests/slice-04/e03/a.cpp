// The same function template with external linkage, written out in two source files, is one function.
#include <cstdio>
template <class T> int next(T) { static int n = 0; return ++n; }
int other();
int main() { next(1); next(1); int o = other(); std::printf("%d %d\n", o, next(1)); }
