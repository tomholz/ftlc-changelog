#include <chrono>
#include <format>
#include <iostream>
int main() {
  using namespace std::chrono;
  sys_seconds t{sys_days{2024y / 5 / 6}};
  auto u = clock_cast<utc_clock>(t);
  std::cout << std::format("{:%Z} {:%Z} {:%Z}\n", clock_cast<tai_clock>(u), clock_cast<gps_clock>(u), t);
}
