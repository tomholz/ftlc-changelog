#include <iostream>
#include <locale>
#include <sstream>
#include <string>
struct NP : std::numpunct<char> {
  char do_thousands_sep() const override { return '_'; }
  std::string do_grouping() const override { return "\3"; }
};
int main() {
  std::locale::global(std::locale(std::locale::classic(), new NP));
  std::ostringstream o;
  o << 1234567;
  std::stringbuf b;
  std::cout << o.str() << ' ' << (o.getloc() == std::locale()) << (b.getloc() == std::locale()) << '\n';
}
