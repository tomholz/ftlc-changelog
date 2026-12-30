// A partial specialization declared again after its definition.
#include <cstdio>
template <class T> struct P { static constexpr int v = 1; };
template <class T> struct P<T*> { static constexpr int v = 2; };
template <class T> struct P<T*>;
int main() { std::printf("%d %d\n", P<int>::v, P<int*>::v); }
