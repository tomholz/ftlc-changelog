// Two files give one class template partial specializations with different constraints.
#include <cstdio>
#include "t.h"
template <class T> requires (sizeof(T) == 1) struct A<T> { static constexpr int v = 1; };
template <class T> requires (sizeof(T) == 1) constexpr int w<T> = 1;
int other();
int main() { std::printf("%d %d %d\n", A<char>::v, w<char>, other()); }
