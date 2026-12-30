#include <random>
int main() {
  using E = std::independent_bits_engine<std::minstd_rand, 33, unsigned>;
  return sizeof(E) == 0;
}
