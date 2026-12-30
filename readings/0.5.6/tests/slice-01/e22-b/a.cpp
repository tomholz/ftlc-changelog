#include <cstdio>
#include "q.h"
int from_b();
int main() { Q<int> q(2.5, 1); R r(1.5); std::printf("%d %d\n", q.v + r.v, from_b()); }
