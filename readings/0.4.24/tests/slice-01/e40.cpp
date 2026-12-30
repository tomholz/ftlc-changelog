#include <cstdio>
struct M { template <class T> M(T) {} int v = 3; };
struct D : M { using M::M; D(int x) : M(x) {} int g() { return this->M::v; } M h() { return M(2); } };
int main() { D d(1); M m(1); std::printf("%d %d %d %d\n", d.g(), d.M::v, m.M::v, d.h().v); D::M n(4); std::printf("%d\n", n.v); }
