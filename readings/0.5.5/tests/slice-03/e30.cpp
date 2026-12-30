#include <cstdio>
#include <cstring>
struct S { char a; int b; unsigned c : 3; };
int main() {
    S s; std::memset(&s, 0xff, sizeof s);
    __builtin_clear_padding(&s);
    unsigned char r[sizeof s]; std::memcpy(r, &s, sizeof s);
    for (unsigned char x : r) std::printf("%02x ", x);
    std::puts("");
}
