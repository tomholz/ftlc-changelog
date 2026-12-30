#include <cstdio>
int main() {
    char v[7] = {};
    auto outer = [&](int q) {
        auto inner = [&](auto x) { return int(x + sizeof(v)) + q; };
        return inner(1);
    };
    std::printf("%d\n", outer(10));
}
