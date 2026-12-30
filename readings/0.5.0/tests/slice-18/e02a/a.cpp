#include <cstdio>
namespace n { struct S { int a; }; int g(S* p); }
int h();
int main() { n::S s{5}; std::printf("%d %d\n", n::g(&s), h()); }
