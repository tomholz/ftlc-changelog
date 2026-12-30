#include <iostream>
#include <regex>
#include <string>
int main() {
  std::string p = std::string(1000000, '(') + "a" + std::string(1000000, ')');
  try { std::regex r(p); std::cout << "accepted\n"; }
  catch (const std::regex_error& e) { std::cout << "regex_error " << e.what() << "\n"; }
}
