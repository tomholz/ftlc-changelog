#include <cstdio>
#include <string>
std::string trail;
int num(const char* n, int v) { trail += n; return v; }
int main() {
    std::string s = "abcdefgh", t = "XYZW";
    s.replace(num("a", 1), num("b", 2), t, num("c", 1), num("d", 2));
    std::string u(t, num("e", 1), num("f", 2));
    std::printf("%s %s %s\n", trail.c_str(), s.c_str(), u.c_str());
}
