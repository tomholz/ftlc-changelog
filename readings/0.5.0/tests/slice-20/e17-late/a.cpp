#include <cstdio>
#include "s.h"
template <class T> int pick(typename T::A* p);
template <class T> int pick(typename T::B* p);
int main() { std::printf("%d %d\n", pick<S>((char*)0), pick<S>((long*)0)); }
