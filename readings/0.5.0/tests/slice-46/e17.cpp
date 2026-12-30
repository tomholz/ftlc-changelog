#include <chrono>
#include <cstdio>
#include <sstream>
#include <string>
int main() {
  std::istringstream in("1.5 tail");
  std::chrono::duration<double> t{};
  in >> std::chrono::parse("%S", t);
  std::string rest;
  bool ok = bool(in);
  in >> rest;
  std::printf("%d %g '%s'\n", ok, t.count(), rest.c_str());
}
