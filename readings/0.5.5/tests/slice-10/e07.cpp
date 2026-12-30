#include <iostream>
#include <sstream>
template <class C> struct Buf : std::basic_stringbuf<C> {
  using std::basic_stringbuf<C>::basic_stringbuf;
  using Tr = std::char_traits<C>;
  bool back() { this->sbumpc(); return this->pbackfail(Tr::eof()) == Tr::not_eof(Tr::eof()); }
};
int main() {
  Buf<char> n("abc");
  Buf<wchar_t> w(L"abc");
  std::cout << "narrow " << n.back() << " wide " << w.back() << "\n";
}
