#include <iostream>
struct Buf : std::streambuf {
  int_type underflow() override { throw 1; }
};
int main() {
  Buf b;
  std::istream in(&b);
  in >> std::noskipws;
  bool v = true;
  in >> v;
  std::cout << "bad " << in.bad() << " value " << v << "\n";
}
