#include <cstdio>
__attribute__((noinline)) double g(double a, double b, double c, double d, double e, double f, double x, double y) {
  return a + 2 * b + 4 * c + 8 * d + 16 * e + 32 * f + 64 * x + 128 * y;
}
__attribute__((noinline)) double run(double a, double b, double c, double d, double e, double f, double x, double y, const double* t, int n) {
  double r = 0;
  double p0 = t[0], p1 = t[1], p2 = t[2], p3 = t[3], p4 = t[4], p5 = t[5], p6 = t[6], p7 = t[7], p8 = t[8];
  for (int i = 0; i < n; ++i) {
    r += p0 * a + p1 * b + p2 * c + p3 * d + p4 * e + p5 * f + p6 * x + p7 * y + p8;
    p0 += r; p1 -= a; p2 += b; p3 -= c; p4 += d; p5 -= e; p6 += f; p7 -= x; p8 += y;
  }
  return g(b, a, a, c, f, d, e, x) + r + p0 + p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
}
int main() {
  double t[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  for (int n = 0; n < 4; ++n) std::printf("%.0f\n", run(1, 2, 3, 4, 5, 6, 7, 8, t, n));
}
