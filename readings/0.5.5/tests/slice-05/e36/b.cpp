#include <cstdio>
#include "s.h"
template <> int S<int>::f();
template <> int S<int>::g();
int main() { S<int> s; printf("%d %d %d\n", s.f(), s.g(), S<char>().f()); }
