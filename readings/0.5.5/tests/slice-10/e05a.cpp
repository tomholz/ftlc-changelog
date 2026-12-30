#include <iostream>
struct Buf : std::streambuf {
  char c[2] = {'t', 'r'};
  bool given = false;
  int_type underflow() override {
    if (given) throw 1;
    given = true;
    setg(c, c, c + 2);
    return 't';
  }
};
int main() {
  Buf b;
  std::istream in(&b);
  bool v = false;
  try {
    in >> std::boolalpha >> v;
    std::cout << "returned, bad " << in.bad() << "\n";
  } catch (int) { std::cout << "exception left the operator\n"; }
}
