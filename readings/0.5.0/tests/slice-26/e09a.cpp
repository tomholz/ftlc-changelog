#include <algorithm>
#include <cstdio>
#include <utility>
#include <vector>
static int n;
struct X { int v; };
template <> void std::swap<X>(X& a, X& b) noexcept { ++n; int t = a.v; a.v = b.v; b.v = t; }
int main() {
    X a{1}, b{2};
    std::swap(a, b);
    std::printf("direct %d\n", n); n = 0;
    { using std::swap; swap(a, b); }
    std::printf("using %d\n", n); n = 0;
    std::pair<X, int> p{{1}, 1}, q{{2}, 2};
    p.swap(q);
    std::printf("pair %d\n", n); n = 0;
    X m[2] = {{1}, {2}}, k[2] = {{3}, {4}};
    std::swap(m, k);
    std::printf("array %d\n", n); n = 0;
    std::iter_swap(&m[0], &m[1]);
    std::printf("iter_swap %d\n", n); n = 0;
    std::vector<X> v{{1}, {2}, {3}, {4}};
    std::reverse(v.begin(), v.end());
    std::printf("reverse %d, first %d\n", n, v[0].v);
}
