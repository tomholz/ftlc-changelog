#include <bitset>
#include <iostream>
struct Buf : std::streambuf {
  char c[2] = {'1', '0'};
  bool given = false;
  int_type underflow() override {
    if (given) return traits_type::eof();
    given = true;
    setg(c, c, c + 2);
    return '1';
  }
};
int main() {
  Buf b;
  std::istream in(&b);
  in.exceptions(std::ios::eofbit);
  std::bitset<8> s;
  try { in >> s; } catch (const std::ios_base::failure&) { std::cout << "failure "; }
  std::cout << s << " eof " << in.eof() << " exceptions kept " << (in.exceptions() == std::ios::eofbit) << "\n";
}
