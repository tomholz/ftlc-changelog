#include <cstdio>
#include <string>
#include <string_view>
struct Both {
  operator std::string_view() const { return "x"; }
  operator std::size_t() const { return 1; }
};
struct View {
  operator std::string_view() const { return "ab"; }
};
int main() {
  std::string s = "hello";
  s.insert(Both(), View());
  std::printf("%s\n", s.c_str());
}
