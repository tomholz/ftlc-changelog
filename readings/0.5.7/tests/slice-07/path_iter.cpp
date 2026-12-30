#include <filesystem>
#include <iostream>
#include <string>
int main() {
  std::u16string w = u"\u00e9";
  std::filesystem::path p, q("d"), r("n");
  p.assign(w.begin(), w.end());
  q.append(w.begin(), w.end());
  r.concat(w.begin(), w.end());
  std::cout << p.string().size() << ' ' << q.string().size() << ' ' << r.string().size() << '\n';
}
