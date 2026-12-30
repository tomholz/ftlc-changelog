#include <iostream>
#include <sstream>
template <class C> struct Ios : std::basic_ios<C> {
  explicit Ios(std::basic_streambuf<C>* b) { this->init(b); }
  void take(Ios& o) { this->move(o); }
};
int main() {
  std::stringbuf a, b;
  Ios<char> x(&a), y(&b);
  x.take(y);
  std::cout << "narrow null " << (x.rdbuf() == nullptr) << "\n";
  std::wstringbuf wa, wb;
  Ios<wchar_t> wx(&wa), wy(&wb);
  wx.take(wy);
  std::cout << "wide null " << (wx.rdbuf() == nullptr) << "\n";
}
