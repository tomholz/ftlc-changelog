#include <random>
int main() {
  using E = std::shuffle_order_engine<std::minstd_rand, 0>;
  return sizeof(E) == 0;
}
