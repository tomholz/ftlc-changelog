#include <iostream>
#include <sstream>
int main() {
  std::istringstream s("-9223372036854775806");
  bool b = false;
  s >> b;
  std::cout << b << s.fail() << '\n';
}
