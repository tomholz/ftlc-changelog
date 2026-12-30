// A constructor template with a non-deduced parameter type is a conversion only from what converts to that type.
#include <cstdio>
template <class T> struct Id { using type = T; };
struct N { template <class T = int> N(typename Id<T*>::type) {} };
int f(N) { return 1; }
int f(...) { return 2; }
int main() { int x = 0; std::printf("%d %d\n", f(&x), f(2.5)); }
