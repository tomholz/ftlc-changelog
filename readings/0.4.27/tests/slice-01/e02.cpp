#include <cstdio>
__attribute__((noinline)) double mix(double a, double b, double c, double d, double e, double f, double g, double h) {
  return a + 2 * b + 4 * c + 8 * d + 16 * e + 32 * f + 64 * g + 128 * h;
}
__attribute__((noinline)) double run(double a, double b, double c, double d, double e, double f, double g, double h, int n) {
  double i = a + b, j = b + c, k = c + d, l = d + e, m = e + f, o = f + g, p = g + h, q = h + a;
  for (int x = 0; x < n; ++x) {
    double t = a; a = b; b = c; c = t;
    t = d; d = i; i = j; j = k; k = t;
    t = e; e = l; l = m; m = t;
    t = f; f = o; o = p; p = q; q = t;
    t = g; g = h; h = t + 1;
  }
  return mix(b, a, d, c, f, e, h, g) + 3 * mix(i, j, k, l, m, o, p, q) + 5 * mix(q, p, a, b, k, i, j, c) + 7 * mix(h, g, l, m, o, d, e, f);
}
int main() {
  for (int n = 0; n < 8; ++n) std::printf("%.0f\n", run(1, 2, 3, 4, 5, 6, 7, 8, n));
}
