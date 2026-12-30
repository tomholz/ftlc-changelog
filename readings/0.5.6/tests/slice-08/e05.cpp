#include <string_view>
#include <cstdio>
int main() {
  std::wstring_view w = L"hello world";
  std::u16string_view u = u"hello world";
  std::printf("%d %d %d %d\n", (int)w.find_first_of(L"wox", 0, 1), (int)w.find_last_of(L"ldx", 20, 1),
    (int)u.find_first_not_of(u"hex", 0, 2), (int)u.find_last_not_of(u"dlx", 20, 2));
}
