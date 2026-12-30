// A const char* searched into an smatch.
#include <regex>
int main() {
  std::smatch m;
  std::regex re("b");
  return std::regex_search("abc", m, re) ? 0 : 1;
}
