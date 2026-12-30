#include <chrono>
#include <cstdio>
#include <sstream>
#include <string>
int main() {
  std::istringstream in("12:34:56.789123 tail");
  std::chrono::milliseconds t{};
  in >> std::chrono::parse("%T", t);
  std::string rest;
  bool ok = bool(in);
  in >> rest;
  std::printf("%d %lld '%s'\n", ok, (long long)t.count(), rest.c_str());
}
