#include <cstdio>
#include <tuple>
template <class T> int f(T t) { auto [a, ...r] = t; return a * 100 + (0 + ... + r) + sizeof...(r); }
int main() { std::printf("%d\n", f(std::tuple(1, 2, 3))); int x[4] = {1, 2, 3, 4}; std::printf("%d\n", f(std::tuple(5))); }
