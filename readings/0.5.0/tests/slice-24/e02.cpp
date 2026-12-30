#include <cstdio>
constexpr int keep(const int** out, int i) {
    int x = i & 7;
    *out = &x;
    int r = **out;
    *out = nullptr;
    return r;
}
constexpr int total() {
    const int* p = nullptr;
    int s = 0;
    for (int i = 0; i < 1100000; ++i) s += keep(&p, i);
    return s;
}
constexpr int value = total();
int main() { std::printf("%d\n", value); }
