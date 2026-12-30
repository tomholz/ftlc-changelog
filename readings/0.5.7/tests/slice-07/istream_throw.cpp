#include <iostream>
#include <streambuf>
struct B : std::streambuf {
  int_type underflow() override { return 'a'; }
  std::streamsize showmanyc() override { throw 1; }
  int_type pbackfail(int_type) override { throw 1; }
  pos_type seekoff(off_type, std::ios_base::seekdir, std::ios_base::openmode) override { throw 1; }
  pos_type seekpos(pos_type, std::ios_base::openmode) override { throw 1; }
};
template <class F> void t(F f) {
  B b;
  std::istream s(&b);
  try {
    f(s);
    std::cout << s.bad();
  } catch (int) {
    std::cout << 'x';
  }
}
int main() {
  t([](std::istream& s) { char c; s.readsome(&c, 1); });
  t([](std::istream& s) { s.putback('q'); });
  t([](std::istream& s) { s.unget(); });
  t([](std::istream& s) { s.tellg(); });
  t([](std::istream& s) { s.seekg(0); });
  t([](std::istream& s) { s.seekg(0, std::ios_base::cur); });
  std::cout << '\n';
}
