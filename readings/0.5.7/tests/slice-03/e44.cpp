#include <cstdio>
#include <string>
#include <utility>
struct S : std::string { using std::string::string; int tag = 0; };
int main() {
    S a("x"); std::string c("zzz");
    using std::swap;
    swap(a, c);
    std::printf("%s %s\n", a.c_str(), c.c_str());
    swap(c, a);
    std::printf("%s %s\n", a.c_str(), c.c_str());
}
