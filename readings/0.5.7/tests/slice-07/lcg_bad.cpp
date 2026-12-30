#include <random>
int main() {
  using E = std::linear_congruential_engine<unsigned, 9, 1, 8>;
  return sizeof(E) == 0;
}
