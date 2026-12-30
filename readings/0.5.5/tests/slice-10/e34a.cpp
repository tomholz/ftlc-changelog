#include <bitset>
#include <iostream>
#include <sstream>
int main() {
  std::istringstream in("abc 1011x");
  char t[3];
  in.read(t, 3);
  std::bitset<4> b;
  in >> b;
  std::cout << b << " gcount " << in.gcount() << "\n";
}
