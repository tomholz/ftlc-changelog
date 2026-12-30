#include <cstdio>
int main() {
    char v[7] = {};
    struct L {
        static int g(short q) {
            return [](auto x) { return int(x + sizeof(v) + sizeof(q)); }(1);
        }
    };
    static_assert(requires(long t) { [](auto x) { return x + sizeof(t); }(1); });
    std::printf("%d\n", L::g(1));
}
