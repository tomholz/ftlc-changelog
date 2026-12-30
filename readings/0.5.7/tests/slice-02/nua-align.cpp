#include <cstdio>
#include <cstddef>
struct E {};
struct A { char c; [[no_unique_address]] alignas(8) E e, g; char d; };
struct B { char c; [[no_unique_address]] __attribute__((aligned(16))) int e; };
struct C { char c; [[no_unique_address]] alignas(16) E a; int z; };
int main() { printf("%zu %zu %zu %zu %zu %zu\n", sizeof(A), alignof(A), sizeof(B), offsetof(B, e), sizeof(C), alignof(C)); }
