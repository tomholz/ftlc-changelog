#include <iostream>
#include <random>
int main() {
  int calls = 0;
  std::discrete_distribution<> d(0, 0.0, 1.0, [&](double) { ++calls; return 0.0; });
  auto p = d.probabilities();
  std::cout << "calls " << calls << " size " << p.size() << " is one " << (p.size() == 1 && p[0] == 1.0) << "\n";
}
