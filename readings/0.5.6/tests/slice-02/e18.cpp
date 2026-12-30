#include <string>
#include <cstdio>
int main() {
    std::string s; const char* p = "";
    std::printf("%d %d %d\n", int(noexcept(s.starts_with(p))), int(noexcept(s.ends_with(p))), int(noexcept(s.contains(p))));
}
