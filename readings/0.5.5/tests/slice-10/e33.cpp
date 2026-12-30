#include <bitset>
#include <iostream>
#include <stdexcept>
int main() {
  try {
    std::bitset<8> b("11\0", 3);
    std::cout << b << "\n";
  } catch (const std::invalid_argument&) { std::cout << "invalid_argument\n"; }
}
