#include <cstdio>
class Base { protected: struct P { int n; }; };
class D : Base { static Base::P p; static Base::P* q(); public: static int get() { return p.n + q()->n; } };
Base::P D::p = {3};
Base::P* D::q() { return &p; }
namespace N { class E { struct P { int n; }; static P p; public: static int get() { return p.n; } }; }
N::E::P N::E::p = {4};
int main() { std::printf("%d %d\n", D::get(), N::E::get()); }
