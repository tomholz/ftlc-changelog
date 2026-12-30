#include <iostream>
#include <locale>
#include <sstream>
#include <string>
struct NP : std::numpunct<char> {
  char do_thousands_sep() const override { return '.'; }
  char do_decimal_point() const override { return '.'; }
  std::string do_grouping() const override { return "\3"; }
};
int main() {
  std::istringstream s("1.234");
  s.imbue(std::locale(std::locale::classic(), new NP));
  double v = 0;
  s >> v;
  std::cout << v << ' ' << s.fail() << '\n';
}
