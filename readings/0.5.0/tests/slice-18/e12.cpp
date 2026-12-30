#include <cstdio>
#include <cstring>
#include <new>
#include <string>
struct S { std::string s; unsigned x; S() {} };
alignas(S) unsigned char buf[sizeof(S)];
int main() {
    std::memset(buf, 0xAA, sizeof buf);
    S* p = new (buf) S;
    unsigned char b;
    std::memcpy(&b, reinterpret_cast<unsigned char*>(p) + offsetof(S, x), 1);
    std::printf("%s\n", b == 0xAA ? "untouched" : "zeroed");
    p->~S();
}
