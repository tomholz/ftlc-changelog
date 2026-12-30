#include <cstdio>
namespace N {
struct X {};
template <class A> int find(const A&) { return 7; }
}
int find(...) { return 1; }
template <class T> struct B {};
struct D : B<N::X> {};
int main() { std::printf("%d %d\n", find(D()), find(B<N::X>())); }
