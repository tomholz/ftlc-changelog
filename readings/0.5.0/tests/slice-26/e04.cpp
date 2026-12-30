#include <cstdio>
#include <functional>
static int n;
std::nullptr_t none() { ++n; return nullptr; }
int main() {
    std::function<void()> f = [] {};
    f = none();
    std::function<void()> g = none();
    f = (++n, nullptr);
    std::printf("%d %d %d\n", bool(f), bool(g), n);
}
