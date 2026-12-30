#include <cstdio>
#include <initializer_list>
struct E { E(int) {} };
struct V { int k; V(std::initializer_list<E>) : k(1) {} V(const char *, const char *) : k(2) {} };
int main() { V v{"a", "b"}; std::printf("%d\n", v.k); }
