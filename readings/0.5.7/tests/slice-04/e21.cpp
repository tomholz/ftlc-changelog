// decltype of the name of an overloaded function.
#include <cstdio>
int f(int) { return 1; }
int f(long) { return 2; }
int main() { decltype(f)* p = nullptr; std::printf("%d\n", p == nullptr); }
