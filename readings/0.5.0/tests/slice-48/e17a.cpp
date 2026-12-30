#include <cstdio>
#include <iterator>
#include <ranges>
struct X { int a; }; struct I;
int main() { printf("%d%d%d%d\n", std::indirectly_readable<volatile X*>, std::indirectly_readable<int (*)[3]>, std::indirectly_writable<volatile int*, int>, std::indirectly_writable<const int*, int>);
 printf("%d%d\n", std::indirectly_readable<I*>, std::contiguous_iterator<volatile int*>); }
