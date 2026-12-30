#include "a.h"
#include <cstdio>
int main() { A a; std::printf("%d %d\n", a.f<int>(), A::g<int>()); }
