#include <cstdio>
#include <random>
int main() {
  std::mt19937 a; std::mt19937_64 b; std::ranlux24_base c; std::ranlux48_base d; std::ranlux48 e;
  double s = 0, t = 0; unsigned long x = 0;
  for (int i = 0; i < 1000; i++) {
    s += std::generate_canonical<double, 53>(a); t += std::uniform_real_distribution<double>(0, 1)(b);
    x = x * 31 + c(); x = x * 31 + d(); x = x * 31 + e();
  }
  printf("%a %a %lx\n", s, t, x);
}
