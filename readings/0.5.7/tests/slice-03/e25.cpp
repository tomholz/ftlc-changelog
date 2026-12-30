#include <cstdio>
struct E {};
struct B { int v; };
struct D : B, E {};
struct F { int v; [[no_unique_address]] E e; constexpr F() : v(4), e{E{}} {} };
struct G { [[no_unique_address]] B b; [[no_unique_address]] D d; [[no_unique_address]] E e; };
struct P : D { E z; };
constexpr int run() { D d{{5}, E{}}; F f; G g{{1}, {{2}, E{}}, E{}}; P p{{{3}, E{}}, E{}}; return d.v * 10000 + f.v * 1000 + g.b.v * 100 + g.d.v * 10 + p.v; }
constexpr int k = run();
int main() { std::printf("%d\n", k); }
