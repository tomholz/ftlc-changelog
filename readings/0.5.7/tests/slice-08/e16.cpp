#include <cstdio>
#include <regex>
int main() {
  try {
    std::regex r("(a)\\1", std::regex::ECMAScript | std::regex::nosubs);
    std::printf("compiled\n");
  } catch (const std::regex_error& e) {
    std::printf("regex_error %d\n", e.code() == std::regex_constants::error_backref);
  }
}
