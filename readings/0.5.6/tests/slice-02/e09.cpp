#include <string>
#include <cstdio>
int main() {
    const std::size_t& r = std::string::npos;
    const std::size_t* q = &std::string::npos;
    std::printf("%d %d\n", int(*q == std::size_t(-1)), int(&r == q));
}
