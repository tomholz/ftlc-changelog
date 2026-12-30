#include <cstdio>
#include <functional>
#include <string>
struct F : std::function<int()> { bool on = false; explicit operator bool() const { return on; } };
struct S : std::string { operator bool() const { return !empty(); } };
int main() {
    F f; f.on = true;
    S s; s += "x";
    bool t = true;
    std::printf("%d %d %d %d\n", f && t, t && f, s && t, s || false);
}
