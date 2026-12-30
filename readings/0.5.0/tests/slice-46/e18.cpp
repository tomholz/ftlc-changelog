#include <cmath>
#include <cstdio>
#include <limits>
int main() {
  volatile double z = 0, n = std::numeric_limits<double>::quiet_NaN();
  volatile float zf = 0, nf = std::numeric_limits<float>::quiet_NaN();
  std::printf("%d %d %d\n", std::isnan(std::hypot(n, z, z)), std::isnan(std::hypot(z, n, z)), std::isnan(std::hypot(z, z, n)));
  std::printf("%d %d %d\n", std::isnan(std::hypot(nf, zf, zf)), std::isnan(std::hypot(zf, nf, zf)), std::isnan(std::hypot(zf, zf, nf)));
}
