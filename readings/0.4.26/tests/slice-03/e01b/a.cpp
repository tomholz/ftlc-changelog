#include <iostream>
#include <sstream>
int main() {
  std::istringstream s("1e");
  double d = -1;
  bool a = bool(s >> d);
  double e = -1;
  bool b = bool(std::cin >> e);
  std::cout << a << b << "\n";
}
