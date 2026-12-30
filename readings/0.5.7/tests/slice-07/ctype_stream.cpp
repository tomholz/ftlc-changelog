#include <iostream>
#include <locale>
#include <sstream>
#include <string>
struct CT : std::ctype<char> {
  static const mask* tab() {
    static mask t[table_size];
    for (std::size_t i = 0; i < table_size; ++i) t[i] = classic_table()[i];
    t[(unsigned char)','] |= space;
    return t;
  }
  CT() : std::ctype<char>(tab()) {}
};
int main() {
  std::istringstream is("ab,cd,,7");
  is.imbue(std::locale(std::locale::classic(), new CT));
  std::string a, b;
  int n = 0;
  is >> a >> b >> n;
  std::cout << a << '|' << b << '|' << n << '\n';
}
