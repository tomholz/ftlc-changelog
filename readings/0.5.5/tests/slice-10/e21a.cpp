#include <iostream>
#include <random>
int main() {
  std::mt19937 g;
  std::normal_distribution<> a, b;
  a(g);
  std::cout << "normal equal " << (a == b);
  a(g);
  b(g); b(g);
  std::cout << " " << (a == b) << "\n";
}
