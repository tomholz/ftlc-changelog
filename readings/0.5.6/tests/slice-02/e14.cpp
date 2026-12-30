#include <string>
#include <cstdio>
struct C { operator char() const { return 'x'; } };
int main() { std::string s{C{}, 'b', C{}}; std::puts(s.c_str()); std::string t = {C{}, C{}}; std::puts(t.c_str()); }
