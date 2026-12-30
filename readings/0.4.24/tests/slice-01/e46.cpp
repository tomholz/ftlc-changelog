#include <cstdio>
int main() {
    struct L { int v = 6; };
    enum { K = 7 };
    using I = int;
    auto f = [](L l = L{}, I k = K) { return l.v + k; };
    std::printf("%d\n", f());
}
