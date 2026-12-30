// Large orders and arguments, limits, and arguments outside the domain.
#include <cmath>
#include <cstdio>
#include <limits>
#include <stdexcept>
template <class F> void show(const char* n, F f) {
  try { std::printf("%s %.9g\n", n, f()); }
  catch (const std::domain_error&) { std::printf("%s domain_error\n", n); }
  catch (const std::exception&) { std::printf("%s other exception\n", n); }
}
int main() {
  double inf = std::numeric_limits<double>::infinity();
  show("j(50,60)", [] { return std::cyl_bessel_j(50.0, 60.0); });
  show("j(0.3,1000)", [] { return std::cyl_bessel_j(0.3, 1000.0); });
  show("y(100,20)", [] { return std::cyl_neumann(100.0, 20.0); });
  show("i(20,50)", [] { return std::cyl_bessel_i(20.0, 50.0); });
  show("k(30,2)", [] { return std::cyl_bessel_k(30.0, 2.0); });
  show("k(0,0)", [] { return std::cyl_bessel_k(0.0, 0.0); });
  show("y(1,0)", [] { return std::cyl_neumann(1.0, 0.0); });
  show("j(0,0)", [] { return std::cyl_bessel_j(0.0, 0.0); });
  show("i(0,inf)", [=] { return std::cyl_bessel_i(0.0, inf); });
  show("j(1,-1)", [] { return std::cyl_bessel_j(1.0, -1.0); });
}
