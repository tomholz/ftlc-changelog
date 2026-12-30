#include <memory>
struct A {};
struct B : A {};
struct D { void operator()(A* p) const { delete[] p; } };
void f(std::unique_ptr<A[], D>& p, B* b) { p.reset(b); }
int main() {}
