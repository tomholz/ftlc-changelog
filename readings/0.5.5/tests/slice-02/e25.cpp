#include <cstdio>
#include <vector>
class A { struct P { int v; }; friend class C; };
class C { static std::vector<A::P> mk(); static A::P one(); static const A::P arr[2]; public: static int go(); };
std::vector<A::P> C::mk() { return {{5}}; }
A::P C::one() { return {6}; }
const A::P C::arr[2] = {{1}, {2}};
int C::go() { return mk()[0].v + one().v * 10 + arr[1].v * 100; }
int main() { printf("%d\n", C::go()); }
