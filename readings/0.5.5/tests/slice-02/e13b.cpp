#include <cstdio>
#include <vector>
struct V : std::vector<int> { using vector::vector; struct In { int q; }; };
template <class T> struct W : std::vector<T> { struct In {}; };
int main() { V v{1, 2}; V::size_type k(4); W<int>::size_type(m); m = 5; V::size_type(z) = 6; printf("%d %d %d\n", (int)k, (int)m, (int)z); }
