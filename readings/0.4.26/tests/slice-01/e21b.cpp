#include <cstdio>
struct Base { enum Kind { K1 = 4, K2 }; };
struct Der : Base { };
int main() { enum Der::Kind k = Der::K2; std::printf("%d\n", (int)k); }
