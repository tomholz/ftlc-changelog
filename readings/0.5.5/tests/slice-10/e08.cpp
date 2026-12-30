#include <fstream>
#include <iostream>
struct Buf : std::filebuf {
  int flush() { return overflow(traits_type::eof()); }
};
int main() {
  Buf b;
  b.open("out.txt", std::ios::out);
  b.sputn("hello", 5);
  bool ok = b.flush() != std::char_traits<char>::eof();
  std::ifstream in("out.txt");
  std::string s;
  in >> s;
  std::cout << ok << " in the file: [" << s << "]\n";
}
