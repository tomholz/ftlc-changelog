#include <cstdio>
#include <string>
#include <string_view>
#include <vector>
using Size = unsigned long;
namespace lib { using Count = int; }
template <class T> const char* f(T, Size) { return __PRETTY_FUNCTION__; }
template <class T> const char* g(T, const std::string&) { return __PRETTY_FUNCTION__; }
template <class T> Size h(T, std::string_view) { std::puts(__PRETTY_FUNCTION__); return 0; }
template <class T> const char* k(lib::Count, T) { return __PRETTY_FUNCTION__; }
int main() {
    std::puts(f(1, 2));
    std::puts(g(1, ""));
    h(1, "");
    std::puts(k(1, 2.0));
}
