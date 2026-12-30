#include <cstdio>
#include <string>
struct D { int id; ~D() { std::printf("~%d ", id); } };
template <class T> struct H { T v; H(T t) : v(t) { D d{7}; if (v) return; std::printf("no "); } auto get() { D d{8}; while (true) { D e{9}; if (v) break; } return v; } };
int main() {
    D a{0};
    for (int i = 0; i < 2; ++i) {
        D b{1};
        auto g = [&](auto x) { D c{4}; for (;;) { D e{5}; if (x) return x; break; } return x; };
        struct L { int run(int k) { D z{6}; if (k) return k; return 0; } } l;
        int r = g(1) + l.run(2) + H<int>(3).get();
        std::printf("r%d ", r);
        if (i == 0) continue;
        break;
    }
    std::printf("end ");
}
