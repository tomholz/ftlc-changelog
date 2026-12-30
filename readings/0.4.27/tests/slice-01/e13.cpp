#include <cstdio>
#include <iostream>
#include <string>
int main() {
  FILE* w = std::fopen("in.txt", "w");
  std::fputs("one two\nthree four\n", w);
  std::fclose(w);
  if (!std::freopen("in.txt", "r", stdin)) return 1;
  std::string a, b, c;
  std::cin >> a;
  std::fseek(stdin, 0, SEEK_SET);
  std::cin >> b;
  if (!std::freopen("in.txt", "r", stdin)) return 1;
  std::cin >> c;
  std::cout << a << ' ' << b << ' ' << c << '\n';
}
