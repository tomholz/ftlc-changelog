#include <cstdio>
struct S {
    int v = 7;
    int go() {
        auto outer = [*this](int k) mutable {
            v += k;
            auto inner = [=](auto x) { return v + x; };
            return inner(1);
        };
        return outer(10);
    }
    int go2() { return [this] { return [&](auto x) { return this->v + x; }(2); }(); }
    int go3() { return [*this] { return [&](auto x) { return this->v + x; }(3); }(); }
};
int main() { S s; std::printf("%d", s.go()); std::printf(" %d %d %d\n", s.go2(), s.go3(), s.v); }
