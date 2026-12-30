#include <iostream>
#include <locale>
#include <sstream>
#include <string>
struct CT : std::ctype<char> {
  char do_widen(char c) const override { return c == '\n' ? ';' : c; }
  const char* do_widen(const char* a, const char* e, char* o) const override { for (; a != e; ++a) *o++ = do_widen(*a); return e; }
  char do_narrow(char c, char d) const override { return c == '#' ? d : c; }
};
int main() {
  std::locale l(std::locale::classic(), new CT);
  std::stringstream s("one;two\n");
  s.imbue(l);
  std::string a;
  std::getline(s, a);
  std::ostringstream o;
  o.imbue(l);
  o << 'x' << std::endl;
  std::cout << a.size() << ' ' << o.str().size() << ' ' << (int)o.str()[1] << ' ' << o.narrow('#', '?') << '\n';
}
