#include <random>
int main() {
  using E = std::discard_block_engine<std::minstd_rand, 3, 5>;
  return sizeof(E) == 0;
}
