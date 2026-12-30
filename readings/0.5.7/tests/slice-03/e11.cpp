#include <cstdio>
struct E {};
struct A { char c; alignas(1) [[no_unique_address]] E e; };
struct B { [[no_unique_address]] alignas(1) E e; char c; };
struct C { alignas(4) [[no_unique_address]] E e; int c; };
int main() { std::printf("%zu %zu %zu\n", sizeof(A), sizeof(B), sizeof(C)); }
