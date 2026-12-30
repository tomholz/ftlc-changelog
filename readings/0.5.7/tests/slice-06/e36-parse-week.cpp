#include <chrono>
#include <iostream>
#include <sstream>
using namespace std::chrono;
template <class T> void p(const char* in, const char* f) {
  std::istringstream s(in);
  T d{};
  s >> parse(f, d);
  if (s) std::cout << d << '\n';
  else std::cout << "failed\n";
}
int main() {
  p<sys_days>("2024 10 Mon", "%Y %U %a");
  p<sys_days>("2024 10 Mon", "%Y %W %a");
  p<sys_seconds>("Tue Mar  5 10:20:30 2024", "%c");
}
