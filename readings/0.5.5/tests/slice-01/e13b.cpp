#include <cstdio>
struct S { char c; __attribute__((aligned(8))) unsigned bits : 3; };
int main() { S s{}; s.bits = 5; std::printf("%d %d\n", int(alignof(S)), int(s.bits)); }
