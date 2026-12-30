#include <cstdio>
#include <string>
struct U {
    std::string s;
    U(std::string x) : s(x) {}
    operator std::string() const { return s; }
    bool operator==(const U&) const = default;
};
bool operator==(const std::string&, const U&) { return true; }
int main() { U u("a"); std::string t = "b"; std::printf("%d %d\n", t == u, u == t); }
