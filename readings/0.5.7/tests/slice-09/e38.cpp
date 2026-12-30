#include <cstdio>
#include <regex>
int main() {
  int a = -1, b = -1;
  try { a = std::regex_match("ab", std::regex("[[:ALPHA:]]+")); } catch (const std::regex_error&) {}
  try { b = std::regex_match("4 2", std::regex("[[:d:][:s:]]+")); } catch (const std::regex_error&) {}
  std::printf("%d %d\n", a, b);
}
