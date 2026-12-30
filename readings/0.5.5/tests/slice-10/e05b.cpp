#include <iostream>
struct Buf : std::streambuf {
  char c[2] = {'1', '2'};
  bool given = false;
  int_type underflow() override {
    if (given) throw 1;
    given = true;
    setg(c, c, c + 2);
    return '1';
  }
};
int main() {
  Buf b;
  std::istream in(&b);
  void* v = nullptr;
  try {
    in >> v;
    std::cout << "returned, bad " << in.bad() << "\n";
  } catch (int) { std::cout << "exception left the operator\n"; }
}
