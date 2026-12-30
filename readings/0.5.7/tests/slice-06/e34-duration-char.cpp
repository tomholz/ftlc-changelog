#include <chrono>
#include <iomanip>
#include <iostream>
int main() {
  std::cout << '[' << std::setw(6) << std::chrono::duration<signed char>(65) << "]\n";
  std::cout << '[' << std::setw(6) << std::chrono::duration<char>(65) << "]\n";
}
