#include <cstdio>
#define F(a, b) a ## ## b
#define G(x, ...) x ## __VA_OPT__() ## 3
#define H(a, b, c, ...) a ## b ## c ## __VA_OPT__(1) ## 2
#define STR(x) #x
#define XS(x) STR(x)
int main() { std::puts(XS(F(q, r))); std::puts(XS(G(z, 1))); std::puts(XS(G(z))); std::puts(XS(H(a,,c))); std::puts(XS(H(,,,x))); }
