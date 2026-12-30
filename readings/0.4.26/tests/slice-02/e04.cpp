#include <cstdio>
#include <string>
#include <utility>
#include <vector>
struct S { std::string a, b; std::vector<int> c, d; std::string e; };
int main() {
    S x{"a", "b", {1}, {2}, "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee"};
    const S y = std::move(x);
    S z = y;
    S w = std::move(z);
    printf("%zu %zu %zu %zu\n", x.e.size(), y.e.size(), z.e.size(), w.e.size());
}
