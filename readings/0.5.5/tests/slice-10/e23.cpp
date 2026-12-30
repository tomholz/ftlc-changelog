#include <iostream>
#include <random>
int main() {
  double b[] = {0.0, 1.0}, w[] = {1.0, 1.0};
  std::piecewise_constant_distribution<> c, c2(b, b + 2, w);
  std::piecewise_linear_distribution<> l, l2(b, b + 2, w);
  std::cout << (c == c2) << (l == l2) << "\n";
}
