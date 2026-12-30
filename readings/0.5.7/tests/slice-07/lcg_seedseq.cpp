#include <cstdint>
#include <iostream>
#include <random>
int main() {
  std::seed_seq q{1, 2, 3};
  std::linear_congruential_engine<std::uint64_t, 1664525, 1013904223, 4294967296> e(q);
  std::cout << e() << '\n';
}
