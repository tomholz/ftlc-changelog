#include <cstdio>
struct __attribute__((packed)) P { char c; const int* p; };
constexpr P make(bool first) {
    int x = 5;
    P a{1, &x}, b{2, &x};
    return first ? a : b;
}
constexpr int stale() {
    P p = make(true);
    int y = 7, z = 8;
    const int* q = &y;
    const int* r = &z;
    return *p.p + *q * 0 + *r * 0;
}
constexpr int value = stale();
int main() { std::printf("%d\n", value); }
