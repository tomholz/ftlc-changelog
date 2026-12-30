#include <cstdio>
struct S { int a; int b; };
constexpr S* zero() { return nullptr; }
static const unsigned long off = (unsigned long)&((S*)0)->b;
static const unsigned long nul = (unsigned long)zero();
int arr[off + 1];
int main() { std::printf("%lu %lu %d\n", off, nul, (int)sizeof arr); }
