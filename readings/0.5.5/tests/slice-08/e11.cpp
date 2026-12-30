#include <cstdio>
#include <optional>
struct R { bool v; operator bool() const { return v; } };
bool operator&&(bool, const R&) { return std::puts("own &&"), false; }
bool operator||(bool, const R&) { return std::puts("own ||"), false; }
struct V {
    int n;
    R operator==(const V& o) const { return {n == o.n}; }
    R operator!=(const V& o) const { return {n != o.n}; }
    R operator<(const V& o) const { return {n < o.n}; }
};
int main() {
    std::optional<V> a(V{1}), b(V{1});
    V c{1}, d{2};
    std::printf("%d %d %d %d %d\n", int(a == b), int(a == c), int(a != d), int(a < d), int(c == a));
}
