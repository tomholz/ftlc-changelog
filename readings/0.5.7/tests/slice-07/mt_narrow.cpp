#include <iostream>
#include <random>
using E = std::mersenne_twister_engine<unsigned short, 12, 8, 4, 5, 0x9a1, 3, 0xfff, 4, 0x9d2, 7, 0xef0, 5, 1253>;
int main() {
  E e(5);
  std::cout << (unsigned)E::max();
  for (int i = 0; i < 4; ++i) std::cout << ' ' << (unsigned)e();
  std::cout << '\n';
}
