#include <cstdio>
template <class T, class U> struct P { static constexpr int v = 0; };
using I = int;
template <class T> struct P<T, int>;
template <class T> struct P<T, I> { static constexpr int v = 5; };
int main() { std::printf("%d\n", P<char, int>::v); }
