#include <chrono>
#include <format>
#include <iostream>
int main() {
  using namespace std::chrono;
  std::cout << std::format("[{:%q %Q}] [{:%%%M}] [{:%Q%q}]", seconds(-5), minutes(-7), hours(-1)) << '\n';
}
