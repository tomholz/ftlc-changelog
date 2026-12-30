#include <cstdio>
#include <string>
static std::string log_;
std::size_t num(char c, std::size_t v) { log_ += c; return v; }
std::string str(char c) { log_ += c; return "xyz"; }
int main() {
    std::string s = "abcdef";
    auto show = [&](const char* w) { std::printf("%s %s %s\n", w, log_.c_str(), s.c_str()); log_.clear(); };
    s.replace(num('1', 0), num('2', 1), str('3')); show("replace3");
    s.insert(num('1', 0), str('2'), num('3', 1), num('4', 1)); show("insert4");
    s.insert(num('1', 0), str('2')); show("insert2");
    s.replace(num('1', 0), num('2', 1), str('3'), num('4', 1), num('5', 1)); show("replace5");
    (void)s.compare(num('1', 0), num('2', 1), str('3')); show("compare3");
    s.append(str('1'), num('2', 1), num('3', 1)); show("append3");
    (void)s.substr(num('1', 0), num('2', 1)); show("substr2");
    s.erase(num('1', 0), num('2', 1)); show("erase2");
}
