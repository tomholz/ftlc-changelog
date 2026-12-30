#include <algorithm>
#include <cstdio>
#include <vector>
using std::ranges::max;
using std::ranges::for_each;
struct P { int k; int n; };
bool operator==(const P& a, const P& b) { return a.k == b.k && a.n == b.n; }
int main() {
    std::vector<P> v{{1, 2}, {3, 4}};
    int s = 0;
    for_each(v, [&](int x) { s += x; }, &P::n);
    std::printf("%d %d\n", max({4, 9, 2}), s);
}
