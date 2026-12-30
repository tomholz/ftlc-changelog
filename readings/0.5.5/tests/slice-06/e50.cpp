// An alias template whose type uses a member of the same name.
#include <cstdio>
struct H { double kind(); };
template <class T> using kind = decltype(T().kind());
int main() { std::printf("%d\n", (int)sizeof(kind<H>)); }
