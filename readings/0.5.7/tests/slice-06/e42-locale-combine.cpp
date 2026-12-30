#include <fstream>
#include <iostream>
#include <locale>
int main() {
  std::locale u("C.UTF-8");
  using F = std::codecvt<wchar_t, char, std::mbstate_t>;
  std::locale l = std::locale::classic().combine<F>(u);
  {
    std::wofstream o("t.txt");
    o.imbue(l);
    o << L"\u00e9";
  }
  std::ifstream i("t.txt", std::ios::binary);
  int n = 0;
  while (i.get() != EOF) ++n;
  std::cout << n << '\n';
}
