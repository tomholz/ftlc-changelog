#include <cstdio>
#include <cstring>
struct S { char c; int i; };
int main() {
    S s;
    std::memset(&s, 0xff, sizeof s);
    s.c = 1, s.i = 2;
    __builtin_clear_padding(&s);
    unsigned char b[sizeof s];
    std::memcpy(b, &s, sizeof s);
    for (unsigned char x : b) std::printf("%d ", x);
    std::puts("");
}
