#include <concepts>
#include <cstdio>
#include <utility>
namespace n {
struct A { int v; };
void swap(A& a, A& b) { int t = a.v; a.v = b.v; b.v = t; std::puts("A&"); }
void swap(const A&, const A&) { std::puts("const A&"); }
}
namespace m {
struct A { int v; };
void swap(const A&, const A&) { std::puts("const A&"); }
void swap(A& a, A& b) { int t = a.v; a.v = b.v; b.v = t; std::puts("A&"); }
}
int main() {
    n::A a{1}, b{2}; m::A c{3}, d{4};
    std::ranges::swap(a, b); std::ranges::swap(c, d);
    using std::swap;
    swap(a, b); swap(c, d);
    std::printf("%d %d %d %d\n", a.v, b.v, c.v, d.v);
}
