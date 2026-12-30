#include <iostream>
#include <locale>
#include <sstream>
struct Same : std::numpunct<char> {
  std::string do_truename() const override { return "yes"; }
  std::string do_falsename() const override { return "yes"; }
};
struct Empty : std::numpunct<char> {
  std::string do_truename() const override { return ""; }
  std::string do_falsename() const override { return "no"; }
};
template <class P> void go(const char* text) {
  std::istringstream in(text);
  in.imbue(std::locale(std::locale::classic(), new P));
  bool v = false;
  in >> std::boolalpha >> v;
  std::cout << "value " << v << " fail " << in.fail() << "\n";
}
int main() {
  go<Same>("yes ");
  go<Empty>("x");
}
