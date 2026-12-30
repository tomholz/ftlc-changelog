#include <cstdio>
struct N { operator int() const noexcept; };
struct T { operator int() const; };
int main() { std::printf("%d %d\n", __is_nothrow_convertible(N, int), __is_nothrow_convertible(T, int)); }
