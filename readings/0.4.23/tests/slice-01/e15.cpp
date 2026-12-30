#include <cstdio>
#include <random>
struct Count {
  using result_type = std::mt19937_64::result_type;
  std::mt19937_64 g{1};
  long n = 0;
  static constexpr result_type min() { return std::mt19937_64::min(); }
  static constexpr result_type max() { return std::mt19937_64::max(); }
  result_type operator()() { ++n; return g(); }
};
int main() {
  Count c;
  std::binomial_distribution<int> d(1000000, 0.3);
  double s = 0;
  for (int i = 0; i < 10000; ++i) s += d(c);
  std::printf("few calls: %d, mean ok: %d\n", c.n < 40000, s / 10000 > 299950 && s / 10000 < 300050);
}
