#include <iostream>
#include <locale>
struct CT : std::ctype<char> {
  static const mask* tab() {
    static mask t[table_size];
    t[(unsigned char)'1'] = alpha;
    return t;
  }
  CT() : std::ctype<char>(tab()) {}
  char do_toupper(char) const override { return 'Z'; }
};
int main() {
  std::locale l(std::locale::classic(), new CT);
  std::cout << std::isalpha('1', l) << std::isalpha('a', l) << std::toupper('a', l) << '\n';
}
