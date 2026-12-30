#include <cstdio>
struct A { char c; int i [[gnu::packed]]; };
struct B { char c; __attribute__((packed)) int i; };
struct C { char c; [[gnu::packed]] int i; };
int main() { std::printf("%d %d %d\n", (int)sizeof(A), (int)sizeof(B), (int)sizeof(C)); }
