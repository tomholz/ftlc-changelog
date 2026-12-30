#include <cstdio>
#include <iostream>
int main() {
  FILE* w = std::fopen("in.txt", "w");
  std::fputs("one two\n", w);
  std::fclose(w);
  if (!std::freopen("in.txt", "r", stdin)) return 1;
  char a = char(std::cin.rdbuf()->sgetc()), b = 0;
  std::fseek(stdin, 4, SEEK_SET);
  std::cin >> b;
  std::cout << a << b << '\n';
}
