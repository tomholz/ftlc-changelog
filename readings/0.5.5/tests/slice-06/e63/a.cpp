// std::sqrt of a long double where long double has the size of double.
#include <cmath>
#include <cstdio>
#include <type_traits>
int main() { std::printf("%d %d\n", (int)sizeof(long double), std::is_same_v<decltype(std::sqrt(2.0L)), long double>); }
