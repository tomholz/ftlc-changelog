#include <algorithm>
#include <cstdio>
const int lo = 1, hi = 2;
static const int& same(const int& r) { return r; }
static const int& paren() { return (std::max(lo, hi)); }
static const int& nested() { return std::max(lo, std::max(lo, hi)); }
static const int& arg() { return same(std::min(lo, hi)); }
static const int& plain() { return std::max(lo, hi); }
int main() {
    const int a = 1, b = 2;
    std::printf("%d\n", &std::max(a, b) == &b);
    std::printf("%d %d %d %d\n", &paren() == &hi, &nested() == &hi, &arg() == &lo, &plain() == &hi);
}
