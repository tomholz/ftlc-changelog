#include <cstdio>
#include <string>
struct Both { operator const char*() const { return "p"; } operator std::string() const { return "s"; } };
int main() { std::string s; s += Both{}; std::printf("accepted %s\n", s.c_str()); }
