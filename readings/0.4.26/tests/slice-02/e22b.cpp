#include <cstdio>
struct S { template <class T, class... R> int g(T) { return 3 + (int)sizeof...(R); } };
template <> int S::g(int) { return 30; }
int main() { S s; printf("%d %d\n", s.g(1), s.g<int, int>(1)); }
