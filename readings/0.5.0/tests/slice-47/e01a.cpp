#include <cmath>
#include <cstdio>
#include <type_traits>
int main() {
  std::printf("%.10f %.10f\n", std::cyl_bessel_j(0.0, 1.0), std::cyl_bessel_i(1.5, 2.0));
  std::printf("%.10f %.10f\n", std::cyl_bessel_k(0.5, 1.0), std::cyl_neumann(2.0, 3.0));
  std::printf("%.10f %.10f\n", std::sph_bessel(2, 4.0), std::sph_neumann(1, 2.5));
  std::printf("%.5f %.5f\n", std::cyl_bessel_jf(1.0f, 2.0f), std::sph_besself(1, 1.0f));
  std::printf("%.12Lf %.12Lf\n", std::cyl_neumannl(0.25L, 7.0L), std::sph_neumannl(3, 6.0L));
  static_assert(std::is_same_v<decltype(std::cyl_bessel_j(1, 2.0f)), double>);
  static_assert(std::is_same_v<decltype(std::sph_bessel(1u, 2)), double>);
  std::printf("%.10f\n", std::cyl_bessel_j(1, 2));
}
