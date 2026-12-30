#include <iostream>
#include <locale>
#include <sstream>
#include <string>
struct NP : std::numpunct<char> {
  std::string do_truename() const override { return "yes"; }
  std::string do_falsename() const override { return "yesno"; }
};
int main() {
  std::istringstream s("yes;");
  s.imbue(std::locale(std::locale::classic(), new NP));
  bool a = false;
  s >> std::boolalpha >> a;
  std::cout << a << s.fail() << '\n';
}
