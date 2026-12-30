#include <regex>
#include <string>
#include <vector>
#include <iterator>
#include <cstdio>
namespace app {
struct Ch { wchar_t c; };
struct It {
  using value_type = wchar_t; using difference_type = std::ptrdiff_t; using pointer = const wchar_t*;
  using reference = const wchar_t&; using iterator_category = std::bidirectional_iterator_tag;
  const wchar_t* p = nullptr;
  reference operator*() const { return *p; }
  It& operator++() { ++p; return *this; } It operator++(int) { It t = *this; ++p; return t; }
  It& operator--() { --p; return *this; } It operator--(int) { It t = *this; --p; return t; }
  bool operator==(const It& o) const { return p == o.p; } bool operator!=(const It& o) const { return p != o.p; }
};
template <class I> std::ptrdiff_t distance(I, I) { return 0; }
template <class I> I next(I i, std::ptrdiff_t) { return i; }
}
int main() {
  const wchar_t* s = L"ab12c";
  std::wregex r(L"[0-9]+");
  std::match_results<app::It> m;
  bool ok = std::regex_search(app::It{s}, app::It{s + 5}, m, r);
  std::printf("%d %d\n", (int)ok, ok ? (int)(m[0].first.p - s) : -1);
}
