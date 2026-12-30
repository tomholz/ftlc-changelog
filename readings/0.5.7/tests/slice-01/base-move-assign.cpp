#include <cstdio>
#include <utility>
struct M { int n = 0; M() = default; M& operator=(const M&) { std::puts("copy"); return *this; } M& operator=(M&&) { std::puts("move"); return *this; } };
struct Base { M m; };
struct D : Base { D() = default; D& operator=(D&& o) { Base::operator=(std::move(o)); return *this; } };
struct E : Base { void take(E&& o) { this->Base::operator=(std::move(o)); } };
int main() { D a, b; a = std::move(b); E c, d; c.take(std::move(d)); }
