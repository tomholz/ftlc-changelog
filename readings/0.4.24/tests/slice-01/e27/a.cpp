#include <initializer_list>
struct W { template <unsigned long N> W(const char (&)[N]) : n(N) {} int n; };
int main() { int n = 0; for (W w : {"ab", "cd"}) n += w.n; return n - 6; }
