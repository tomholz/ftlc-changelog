#include <random>
int main() {
  using E = std::subtract_with_carry_engine<unsigned, 24, 10, 10>;
  return sizeof(E) == 0;
}
