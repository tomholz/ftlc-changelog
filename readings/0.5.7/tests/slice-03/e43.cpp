#include <cstdio>
#include <utility>
namespace n {
struct NC { int v; NC(int n) : v(n) {} NC(const NC&) = delete; NC& operator=(const NC&) = delete; };
struct ND : NC { using NC::NC; };
void swap(NC& a, NC& b) { int t = a.v; a.v = b.v; b.v = t; std::puts("NC&"); }
}
int main() {
    n::ND c(3), d(4);
    using std::swap;
    swap(c, d);
    std::printf("%d %d\n", c.v, d.v);
}
