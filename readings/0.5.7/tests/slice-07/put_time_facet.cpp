#include <ctime>
#include <iomanip>
#include <iostream>
#include <locale>
#include <sstream>
struct TP : std::time_put<char> {
  iter_type do_put(iter_type o, std::ios_base&, char, const std::tm*, char f, char) const override { *o++ = '<'; *o++ = f; return o; }
};
int main() {
  std::ostringstream o;
  o.imbue(std::locale(std::locale::classic(), new TP));
  std::tm t{};
  t.tm_mday = 1;
  o << std::put_time(&t, "%Y-%m");
  std::cout << o.str() << '\n';
}
