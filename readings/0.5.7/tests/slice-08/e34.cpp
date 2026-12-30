#include <cstdio>
#include <ctime>
#include <iomanip>
#include <iterator>
#include <locale>
#include <sstream>
struct F : std::time_put<char> {
  iter_type do_put(iter_type o, std::ios_base&, char, const std::tm*, char f, char) const override {
    *o++ = '<'; *o++ = f; *o++ = '>';
    return o;
  }
};
int main() {
  std::tm t{};
  t.tm_year = 126; t.tm_mday = 5;
  std::ostringstream s;
  s.imbue(std::locale(std::locale::classic(), new F));
  s << std::put_time(&t, "%Y-%d");
  std::printf("%s\n", s.str().c_str());
}
