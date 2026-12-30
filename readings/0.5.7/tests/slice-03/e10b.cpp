#include <cstdio>
class K {
    struct P {};
    static int hid(P) { return 1; }
public:
    K() {}
    bool r = requires { K::hid(P{}); };
    bool n = noexcept(K::hid(P{}));
};
int main() { K k; std::printf("%d %d\n", k.r, k.n); }
