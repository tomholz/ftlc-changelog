#include <string_view>
constexpr const int& same(const int& x) { return x; }
constexpr int f() { const int& r = same(41 + 1); return r; }
constexpr int k = f();
int main() { return k - 42; }
