#include <chrono>
#include <iostream>
#include <sstream>
int main() {
  std::istringstream in("2016-12-31 23:59:60");
  std::chrono::sys_seconds t;
  in >> std::chrono::parse("%F %T", t);
  std::cout << (in.fail() ? "fail" : "ok") << "\n";
}
