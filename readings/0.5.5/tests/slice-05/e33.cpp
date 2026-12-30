#include <cstdio>
#include <cstring>
struct B { char x; };
struct S : B { int i; char c; short s; long double ld; unsigned f : 3, g : 7; char arr[3]; struct { char a; int b; } in[2]; };
int main() {
    S s; std::memset(&s, 0xff, sizeof s);
    __builtin_clear_padding(&s);
    unsigned char b[sizeof s]; std::memcpy(b, &s, sizeof s);
    for (unsigned char x : b) printf("%02x", x);
    puts("");
}
