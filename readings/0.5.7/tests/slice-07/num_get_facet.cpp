#include <iostream>
#include <locale>
#include <sstream>
struct NG : std::num_get<char> {
  iter_type do_get(iter_type i, iter_type, std::ios_base&, std::ios_base::iostate&, long& v) const override { ++i; v = 42; return i; }
  iter_type do_get(iter_type i, iter_type, std::ios_base&, std::ios_base::iostate&, bool& v) const override { ++i; v = true; return i; }
  iter_type do_get(iter_type i, iter_type, std::ios_base&, std::ios_base::iostate&, void*& v) const override { ++i; v = &v; return i; }
};
int main() {
  std::istringstream s("0 0 0");
  s.imbue(std::locale(std::locale::classic(), new NG));
  long l = 0;
  bool b = false;
  void* p = nullptr;
  s >> l >> b >> p;
  std::cout << l << b << (p != nullptr) << '\n';
}
