#include <cstdio>
#include <stdexcept>
#include <string>
static int n;
std::size_t len() { ++n; return 1; }
const char* text() { n += 10; return "x"; }
std::string str() { n += 100; return "yy"; }
template <class F> void run(const char* what, F f) {
    n = 0;
    try { f(); std::printf("%s: no exception\n", what); }
    catch (const std::out_of_range&) { std::printf("%s: out_of_range, evaluated %d\n", what, n); }
}
int main() {
    std::string s = "abc";
    run("substr", [&] { (void)s.substr(9, len()); });
    run("erase", [&] { s.erase(9, len()); });
    run("replace", [&] { s.replace(9, len(), text()); });
    run("insert", [&] { s.insert(9, str()); });
    run("compare", [&] { (void)s.compare(9, len(), str()); });
    run("append", [&] { s.append(str(), 9, len()); });
}
