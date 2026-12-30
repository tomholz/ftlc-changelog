#include <cstdio>
#include <string>
using S = std::string;
int main() {
    S s = "abc";
    const auto* p = &std::string::npos;
    std::printf("%d %d %d %d\n", *p == s.npos, S::npos == size_t(-1), (std::string::npos) == s.find('z'), (int)sizeof(std::string::npos));
}
