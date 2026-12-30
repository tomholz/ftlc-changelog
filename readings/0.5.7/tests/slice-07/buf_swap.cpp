#include <iostream>
#include <locale>
#include <streambuf>
struct B : std::streambuf {
  void sw(B& o) { std::streambuf::swap(o); }
};
int main() {
  B a, b;
  std::locale l(std::locale::classic(), new std::numpunct<char>);
  a.pubimbue(l);
  a.sw(b);
  std::cout << (b.getloc() == l) << (a.getloc() == l) << '\n';
}
