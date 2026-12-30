#include <cstdio>
struct S {
    int v = 7;
    int a() { return [*this](auto k) { return [=](auto x) { return v + x; }(k); }(10); }
    int b() { return [*this](auto k) { return [&](auto x) { return [&](auto y) { return this->v + y; }(x); }(k); }(20); }
    int c() { return [=, *this](auto k) mutable { v++; return [&](auto x) { v++; return v + x; }(k); }(30); }
    int d() { auto l = [*this] { return [&](auto x) { return v + x; }; }; return 0 * sizeof l + v; }
};
int main() { S s; std::printf("%d", s.a()); std::printf(" %d", s.b()); std::printf(" %d", s.c()); std::printf(" %d %d\n", s.d(), s.v); }
