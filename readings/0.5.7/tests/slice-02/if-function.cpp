#include <cstdio>
#include <functional>
static std::function<int(int)> make(bool b) { if (b) return [](int x) { return x + 1; }; return nullptr; }
int main() {
    if (std::function<int(int)> f = make(true)) printf("set %d\n", f(4)); else printf("empty\n");
    if (std::function<int(int)> f = make(false)) printf("set\n"); else printf("empty\n");
}
