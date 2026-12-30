#include <cstdio>
template <template <class...> class C> int which() { return 1; }
template <template <template <class> class...> class C> int which() { return 2; }
template <class T> struct X {};
template <template <class> class Q> struct Y {};
int main() { std::printf("%d %d\n", which<X>(), which<Y>()); }
