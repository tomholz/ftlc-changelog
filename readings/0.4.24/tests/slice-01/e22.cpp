#include <cstdio>
#include <string_view>
struct Name { std::string_view s; Name(std::string_view v) : s(v) {} };
int size(const Name &n) { return int(n.s.size()); }
int main(int argc, char **) {
    std::string_view v = "abc";
    Name n("de");
    std::printf("%d %d\n", size(argc > 0 ? v : n), size(argc > 5 ? v : n));
}
