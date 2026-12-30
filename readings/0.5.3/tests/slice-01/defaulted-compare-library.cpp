#include <compare>
#include <cstdio>
#include <string>
struct U { std::string s; U(std::string x) : s(x) {} bool operator==(const U&) const = default; };
int main() { U u("a"); std::string t = "a"; std::printf("%d %d %d\n", u == t, t == u, t != u); }
