// Pointer arithmetic on an object that converts to a reference to an array.
#include <cstdio>
using Arr = int[4];
struct A { Arr d = {1, 2, 3, 4}; operator Arr&() { return d; } };
int main() { A a; std::printf("%d\n", *(a + 2)); }
