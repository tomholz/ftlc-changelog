#include "t.h"
#include <cstdio>
I* make();
int main() { D<int> d; I& i = d; std::printf("%d ", i.v()); I* p = make(); std::printf("%d\n", p->v()); delete p; }
