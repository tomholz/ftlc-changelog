#include "x.h"
#include <cstdio>
int from_a();
namespace N { int show(const X&) { return 2; } }
template <class T> int call(T t) { return show(t); }
int main() { N::X x; std::printf("%d %d %d\n", from_a(), show(x), call(x)); }
