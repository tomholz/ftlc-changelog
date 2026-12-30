#include <cmath>
#include <cstdio>
#include <type_traits>
template <class T> void t(const char* n) {
  T x = T(0.5);
  std::printf("%s %d%d%d%d %d%d%d\n", n, std::is_same_v<decltype(std::sin(x)), T>, std::is_same_v<decltype(std::exp(x)), T>,
              std::is_same_v<decltype(std::cbrt(x)), T>, std::is_same_v<decltype(std::floor(x)), T>,
              std::is_same_v<decltype(std::pow(x, x)), T>, std::is_same_v<decltype(std::hypot(x, x)), T>,
              std::is_same_v<decltype(std::fmod(x, x)), T>);
  std::printf("%.3f %.3f %.3f\n", (double)std::sin(x), (double)std::cbrt(x), (double)std::hypot(x, x));
}
int main() { t<_Float16>("_Float16"), t<_Float32>("_Float32"), t<_Float64>("_Float64"); }
