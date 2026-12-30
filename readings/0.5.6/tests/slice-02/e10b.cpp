#include <vector>
#include <cstdio>
struct N { operator int() const { return 3; } };
struct P { int a, b; };
int main() {
    P q{1, 2};
    std::vector<P> w(N{}, q);
    std::printf("%zu %d\n", w.size(), w[2].b);
}
