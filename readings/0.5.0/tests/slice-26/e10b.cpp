#include <algorithm>
#include <cstdio>
struct S { int f : 5; };
static int read(const int& r) { return r; }
int main() {
    S s{3};
    int x = 2, n = 0;
    std::printf("%d %d\n", read(std::max(s.f, x)), read(std::max((++n, s.f), x)));
    std::printf("%d\n", n);
}
