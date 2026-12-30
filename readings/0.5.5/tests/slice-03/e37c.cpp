#include <cstdio>
#include <vector>
template <class T> class Base { protected: struct P { T n; }; struct Q { using V = int; }; };
class D : Base<int> { static Base<int>::P p; static std::vector<Base<int>::P> l; static Base<int>::Q::V v; public: static int get() { return p.n + l[0].n + v; } };
Base<int>::P D::p = {3};
std::vector<Base<int>::P> D::l = {{4}};
Base<int>::Q::V D::v = 5;
int main() { std::printf("%d\n", D::get()); }
