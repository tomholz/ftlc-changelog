// Floating-point charconv functions, reached directly, through a pasted name and from a template.
#include <charconv>
#include <cstdio>
#define JOIN(a, b) a##b
template <class T> T back(const char* b, const char* e) {
    T v{};
    std::JOIN(from_, chars)(b, e, v);
    return v;
}
int main() {
    char b[64];
    auto r = std::to_chars(b, b + 64, 0.1);
    *r.ptr = 0;
    std::printf("%s %d\n", b, back<double>(b, r.ptr) == 0.1);
    r = std::to_chars(b, b + 64, 1.5f, std::chars_format::scientific, 3);
    *r.ptr = 0;
    std::printf("%s %d\n", b, back<float>(b, r.ptr) == 1.5f);
    r = std::to_chars(b, b + 64, 2.25L);
    *r.ptr = 0;
    std::printf("%s\n", b);
}
