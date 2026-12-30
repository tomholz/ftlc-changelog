#include <cstdio>
#include <regex>
int main() {
  try {
    std::regex r("(a)\\1", std::regex::ECMAScript | std::regex::nosubs);
    std::puts("accepted");
  } catch (const std::regex_error& e) {
    std::puts(e.code() == std::regex_constants::error_backref ? "error_backref" : "other error");
  }
}
