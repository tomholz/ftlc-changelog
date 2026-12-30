#include <format>
#include <cstdio>
#include <iterator>
#include <string>
int main() {
  std::wstring s;
  auto r = std::format_to_n(std::back_inserter(s), -1, L"{}", 12345);
  std::printf("%d %d\n", (int)s.size(), (int)r.size);
}
