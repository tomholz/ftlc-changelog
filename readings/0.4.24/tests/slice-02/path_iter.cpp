#include <cstdio>
#include <filesystem>
#include <iterator>
namespace fs = std::filesystem;
int main() {
    // Iterators of one path taken at different times; decrement from end and past a trailing slash.
    fs::path p("/usr//lib/x/");
    auto a = std::next(p.begin(), 2);
    for (auto i = p.end(); i != p.begin();) { --i; std::printf("[%s]", i->c_str()); }
    fs::path q("a/b"), r("c/d");
    std::printf(" %d %d\n", int(a == std::next(p.begin(), 2)), int(q.begin() == r.begin()));
    fs::path root("//");
    for (auto& e : root) std::printf("(%s)", e.c_str());
    std::printf("\n");
}
