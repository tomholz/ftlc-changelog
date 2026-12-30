// (z * w) / w for small whole numbers: the exact quotient is z.
#include <complex>
#include <cstdio>
template <class T> int misses() {
  int bad = 0;
  for (int a = -6; a <= 6; ++a)
    for (int b = -6; b <= 6; ++b)
      for (int c = 1; c <= 12; ++c)
        for (int d = 1; d <= 12; ++d) {
          volatile T re = a * c - b * d, im = a * d + b * c, wr = c, wi = d;
          std::complex<T> q = std::complex<T>(re, im) / std::complex<T>(wr, wi);
          bad += q.real() != a || q.imag() != b;
        }
  return bad;
}
int main() {
  std::printf("double: %d inexact of 24336\n", misses<double>());
  std::printf("float: %d inexact of 24336\n", misses<float>());
}
