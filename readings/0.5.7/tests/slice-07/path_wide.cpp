#include <filesystem>
#include <iostream>
#include <list>
#include <string>
#include <string_view>
namespace fs = std::filesystem;
int main() {
  std::wstring_view w = L"d/\u00e9";
  fs::path a(w);
  std::list<char> l{'a', 'b', '\0'};
  fs::path b(l.begin());
  fs::path c("x");
  c += L'\u00e9';
  std::cout << a.string() << ' ' << b.string() << ' ' << c.string() << '\n';
}
