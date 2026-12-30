#include <cstdio>
struct S { template <class T> int f(T); };
int main() { std::printf("%d\n", S().f(2)); }
