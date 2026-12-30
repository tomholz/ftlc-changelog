#include <cstdio>
#include <iostream>
int main() {
  FILE* w = std::fopen("in.txt", "w");
  std::fputs("one two\n", w);
  std::fclose(w);
  if (!std::freopen("in.txt", "r", stdin)) return 1;
  char a = char(std::cin.rdbuf()->sgetc());
  std::fseek(stdin, 4, SEEK_SET);
  char b = char(std::cin.rdbuf()->sgetc());
  std::cout << a << b << '\n';
}
