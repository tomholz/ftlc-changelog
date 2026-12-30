#include <cstdio>
struct P { int x; double d; char c[3]; };
int g;
struct Q { const int* p; };
template <P p> void f() { std::puts(__PRETTY_FUNCTION__); }
template <Q q> void h() { std::puts(__PRETTY_FUNCTION__); }
int main() { f<P{1, 2.5, "ab"}>(); h<Q{&g}>(); h<Q{nullptr}>(); }
