// A program's class template that is only named inside a library template is not instantiated.
#include <cstdio>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>
template <class T> struct Bad { static_assert(sizeof(T) > 100, "instantiated"); };
template <class T> struct Id { using type = T; };
using V = std::vector<Bad<int>>;
using P = std::pair<Bad<int>*, int>;
using Q = std::vector<Bad<int>*>;
Bad<int>* gp;
Q q;
P p{gp, 3};
int main() { std::printf("%d %d\n", int(q.size()), p.second); }
