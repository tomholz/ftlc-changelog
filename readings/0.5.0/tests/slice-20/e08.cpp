#include <cstdio>
#include <vector>
#include <initializer_list>
struct T { int k; T(int v) : k(v) {} T(T&) : k(100) {} T(const T&) : k(200) {} };
int main() { std::initializer_list<T> l{T(1), T(2)}; std::vector<T> v(l); std::printf("%d\n", v[0].k); }
