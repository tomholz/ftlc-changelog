// Explicit specialization for an lvalue of a template that takes a forwarding reference.
#include <cstdio>
template <class T> int f(T&&) { return 1; }
template <> int f(int&) { return 2; }
template <> int f(const int&) { return 3; }
template <> int f(int&&) { return 4; }
int main() { int i = 0; const int c = 0; std::printf("%d %d %d %d\n", f(i), f(c), f(1), f(1.0)); }
