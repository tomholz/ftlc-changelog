#include <iostream>
#include <sstream>
int main() {
  std::ostringstream o;
  o.setstate(std::ios::eofbit);
  o << static_cast<std::streambuf*>(nullptr);
  std::cout << "bad " << o.bad() << "\n";
}
