#include <codecvt>
#include <cstdio>
#include <locale>
#include <string>
int main() {
  std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> c;
  std::u32string s = c.from_bytes(std::string(1000, 'a'));
  std::printf("%d %d\n", (int)s.size(), s.capacity() < 3000);
}
