#include <algorithm>
#include <iostream>
#include <random>
int swaps;
struct X {
  int v;
  friend void swap(X& a, X& b) { ++swaps; int t = a.v; a.v = b.v; b.v = t; }
};
struct Top {
  using result_type = unsigned;
  static constexpr unsigned min() { return 0; }
  static constexpr unsigned max() { return 0xffffffffu; }
  std::mt19937 g;
  unsigned operator()() { return g(); }
};
int main() {
  X a[2] = {{0}, {1}};
  Top g;
  for (int i = 0; i < 100; i++) std::shuffle(a, a + 2, g);
  std::cout << "a swap in every round " << (swaps == 100) << "\n";
}
