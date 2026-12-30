#include <chrono>
#include <cstdio>
#include <iomanip>
#include <sstream>
struct R {
  int v;
  constexpr R(int i = 0) : v(i) {}
};
std::wostream& operator<<(std::wostream& o, const R& r) { return o << r.v; }
int main() {
  std::wostringstream o;
  o << std::setw(6) << std::chrono::duration<R>(R(12));
  for (wchar_t c : o.str()) std::putchar((char)c);
  std::puts("|");
}
