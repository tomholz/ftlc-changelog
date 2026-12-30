#include <cstdio>
#include <string>
struct V { operator const char*() const { return "hello"; } };
int main() { V v; std::string s(v, 3); std::string t(v, 1ul, 2ul); std::printf("%s %s\n", s.c_str(), t.c_str()); }
