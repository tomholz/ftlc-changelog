#include <cstdio>
#include <optional>
struct R { bool v; operator bool() const { return v; } };
bool operator&&(bool, const R&) = delete;
bool operator||(bool, const R&) = delete;
struct V { int n; };
R operator==(const V& a, const V& b) { return {a.n == b.n}; }
int main() {
    V x{1};
    std::optional<V&> r(x);
    std::printf("%d\n", int(r == V{1}));
}
