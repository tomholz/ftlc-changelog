#include <cstdio>
struct Base { struct In { int k; In(int); ~In(); static int v; int h() const; }; };
struct D : Base {};
D::In::In(int a) : k(a) {}
D::In::~In() {}
int D::In::v = 2;
int D::In::h() const { return k; }
int main() { D::In i(8); printf("%d %d\n", i.h(), D::In::v); }
