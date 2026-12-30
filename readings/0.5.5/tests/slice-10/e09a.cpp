#include <iostream>
struct Buf : std::wstreambuf {
  int single = 0, block = 0;
  int_type overflow(int_type c) override { ++single; return traits_type::not_eof(c); }
  std::streamsize xsputn(const wchar_t*, std::streamsize n) override { ++block; return n; }
};
int main() {
  Buf b;
  std::wostream o(&b);
  o.width(100);
  o << L"ab";
  std::cout << "single " << b.single << " few blocks " << (b.block < 10) << "\n";
}
