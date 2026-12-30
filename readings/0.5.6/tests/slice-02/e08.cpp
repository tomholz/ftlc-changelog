#include <string>
#include <cstdio>
struct S : std::string { using std::string::string; };
struct S2 : S {};
int main() {
    std::printf("%d %d\n", S::npos == std::string::npos, S2::npos == std::string::npos);
    const std::size_t* p = &S::npos;
    const std::size_t& r = std::string::npos;
    const std::size_t* q = &std::string::npos;
    std::printf("%d %d %d\n", *p == std::size_t(-1), &r == q, p == q);
}
