#include <iostream>
#include <regex>
#include <string>
int main() {
  std::string p(40, '(');
  p += "a\\36" + std::string(40, ')');
  try { std::regex r(p); std::cout << "accepted\n"; }
  catch (const std::regex_error& e) { std::cout << "error " << (e.code() == std::regex_constants::error_backref) << "\n"; }
}
