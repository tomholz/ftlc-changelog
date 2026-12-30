#include <iostream>
#include <random>
template <class D> void go(const char* n) {
  std::mt19937 g;
  D a, b;
  a(g);
  std::cout << n << " " << (a == b) << "\n";
}
int main() {
  go<std::lognormal_distribution<>>("lognormal");
  go<std::cauchy_distribution<>>("cauchy");
}
