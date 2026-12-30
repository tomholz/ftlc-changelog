#include <chrono>
#include <iostream>
#include <locale>
#include <sstream>
struct P : std::numpunct<char> { char do_decimal_point() const override { return ','; } };
int main() {
  std::istringstream s("10:20:30,5");
  s.imbue(std::locale(std::locale::classic(), new P));
  std::chrono::milliseconds d{};
  s >> std::chrono::parse("%T", d);
  std::cout << d.count() << ' ' << !s << '\n';
}
