#include <cstdio>
#include <functional>
int twice(int x) { return 2 * x; }
int main() {
    int n = 0;
    std::function<int(int)> f;
    f = (++n, twice);
    std::printf("%d %d\n", f(4), n);
}
