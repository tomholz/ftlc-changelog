#include <chrono>
#include <iostream>
#include <sstream>
using namespace std::chrono;
template <class T> void p(const char* in, const char* f) {
  std::istringstream s(in);
  T d{};
  s >> parse(f, d);
  if (s) std::cout << f << ' ' << d << '\n';
  else std::cout << f << " failed\n";
}
int main() {
  p<year>("20", "%C");
  p<sys_seconds>("2024-03-05 10:00:00 0130", "%F %T %z");
  p<month>("Marchx", "%bx");
  p<sys_time<milliseconds>>("2024-03-05 10:00:01.234567", "%F %H:%M:%5S");
}
