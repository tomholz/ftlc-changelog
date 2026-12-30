#include <cmath>
#include <cstdio>
#include <type_traits>
int main() { long double x = 2.0L; std::printf("%.19Lf %d\n", std::sqrt(x), (int)std::is_same_v<decltype(std::sqrt(x)), long double>); }
