#include <chrono>
#include <cstdio>
#include <locale>
#include <sstream>
struct Comma : std::numpunct<wchar_t> {
  wchar_t do_decimal_point() const override { return L','; }
};
int main() {
  std::wistringstream in(L"12,250");
  in.imbue(std::locale(std::locale::classic(), new Comma));
  std::chrono::milliseconds t{0};
  in >> std::chrono::parse(L"%S", t);
  std::printf("%d %lld\n", !in.fail(), (long long)t.count());
}
