// __builtin_clear_padding.
#include <cstdio>
#include <cstring>
struct S { char c; int i; short b : 5; };
int main() {
    S s; std::memset(&s, 0xff, sizeof s); s.c = 1; s.i = 2; s.b = 3;
    __builtin_clear_padding(&s);
    unsigned char b[sizeof s]; std::memcpy(b, &s, sizeof s);
    for (unsigned char x : b) std::printf("%02x", x);
    std::printf("\n");
}
