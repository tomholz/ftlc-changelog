#include <iostream>
#include <locale>
#include <sstream>
struct NP : std::num_put<char> {
  iter_type do_put(iter_type o, std::ios_base&, char, long) const override { *o++ = 'L'; return o; }
  iter_type do_put(iter_type o, std::ios_base&, char, long long) const override { *o++ = 'Q'; return o; }
  iter_type do_put(iter_type o, std::ios_base&, char, unsigned long) const override { *o++ = 'U'; return o; }
  iter_type do_put(iter_type o, std::ios_base&, char, double) const override { *o++ = 'D'; return o; }
  iter_type do_put(iter_type o, std::ios_base&, char, bool) const override { *o++ = 'B'; return o; }
  iter_type do_put(iter_type o, std::ios_base&, char, const void*) const override { *o++ = 'P'; return o; }
};
int main() {
  std::ostringstream o;
  o.imbue(std::locale(std::locale::classic(), new NP));
  o << 1 << 2LL << 3u << 1.5 << true << (const void*)0;
  std::cout << o.str() << '\n';
}
