#include <compare>
#include <cstdio>
#include <string>
struct U {
    std::string s;
    U(std::string x) : s(x) {}
    bool operator==(const U&) const = default;
    bool operator==(const std::string&) const { return true; }
};
int main() { U u("a"); std::string t = "b"; std::printf("%d %d %d\n", u == t, t == u, t != u); }
