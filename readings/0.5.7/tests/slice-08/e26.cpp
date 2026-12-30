#include <cstdio>
#include <span>
#include <spanstream>
int main() {
  char d[5] = {'1', '2', '3', '4', '5'};
  std::ispanstream s(std::span<char>(d, 5), std::ios::in | std::ios::out);
  std::printf("%d\n", (int)s.span().size());
}
