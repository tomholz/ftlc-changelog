#include <cstdio>
struct A { operator int() const noexcept; operator long() const; };
struct B { operator int() const; };
int main() { std::printf("%d %d\n", int(__is_nothrow_convertible(A, int)), int(__is_nothrow_convertible(B, int))); }
