// A template parameter whose type is "typename ::Name::type".
#include <cstdio>
struct H { using type = int; };
template <typename ::H::type N> int f() { return N; }
int main() { std::printf("%d\n", f<5>()); }
