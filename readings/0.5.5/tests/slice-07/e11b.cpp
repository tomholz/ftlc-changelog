#include <cstdio>
struct A { A(); int a; };
struct B { B() {} int a; };
struct C { C(const C&); int a; };
struct D { D(int); int a; };
int main() { std::printf("%d%d%d%d\n", int(__is_literal_type(A)), int(__is_literal_type(B)), int(__is_literal_type(C)), int(__is_literal_type(D))); }
