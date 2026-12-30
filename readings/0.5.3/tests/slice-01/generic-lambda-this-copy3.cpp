#include <cstdio>
template <class U> struct S {
    U v = 7;
    int w() const { return v * 2; }
    int a() { return [*this] { return [&] { return [&](auto x) { return w() + x; }(1); }(); }(); }
    int b() { return [=, *this](auto k) { return [=] { return [=](auto x) { return w() + v + x; }(1); }(); }(0); }
    int c(this auto& self) { return [&] { return [&](auto x) { return self.w() + x; }(2); }(); }
    int e = [this] { return [&](auto x) { return w() + x; }(3); }();
};
int main() { S<int> s; std::printf("%d", s.a()); std::printf(" %d", s.b()); std::printf(" %d", s.c()); std::printf(" %d\n", s.e); }
