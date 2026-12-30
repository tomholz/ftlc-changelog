#include <cstdio>
template <int... I> void f() { std::puts(__PRETTY_FUNCTION__); }
template <char... C> void g() { std::puts(__PRETTY_FUNCTION__); }
template <auto... A> void h() { std::puts(__PRETTY_FUNCTION__); }
template <bool... B> void k() { std::puts(__PRETTY_FUNCTION__); }
int main() { f<1, -2, 3>(); f<>(); g<'a', 'b'>(); h<1, 'c', true>(); k<true, false>(); }
