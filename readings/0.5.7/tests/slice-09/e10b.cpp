#include <format>
#include <cstdio>
#include <utility>
static void t(const wchar_t* f) {
  std::pair<int, int> p(1, 2);
  try {
    std::wstring s = std::vformat(f, std::make_wformat_args(p));
    std::printf("size %d\n", (int)s.size());
  } catch (const std::format_error&) {
    std::puts("format_error");
  }
}
int main() {
  t(L"{::d}");
  t(L"{:nm}");
  t(L"{:s}");
}
