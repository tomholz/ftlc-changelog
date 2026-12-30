// An undefined function whose address is taken only in an inline function that nothing uses.
#include <cstdio>
void missing(int);
void ok(int x) { std::printf("%d\n", x); }
void (*volatile slot)(int) = ok;
inline void unused() { slot = missing; }
int main() { slot(3); }
