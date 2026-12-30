#include "t.h"
template <class T> requires (sizeof(T) == 4) struct A<T> { static constexpr int v = 4; };
template <class T> requires (sizeof(T) == 4) constexpr int w<T> = 4;
int other() { return A<int>::v * 10 + w<int>; }
