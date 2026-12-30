#include <cstdint>
#include <cstdio>
#define PAIR(n) \
    [[gnu::noinline]] int run##n(int x) { asm volatile(""); return x * 5 + n; } \
    [[gnu::noinline]] int idle##n(int x) { std::printf("idle %d\n", x + n); return x * n; }
PAIR(1) PAIR(2) PAIR(3) PAIR(4)
using F = int (*)(int);
F volatile run[] = {run1, run2, run3, run4};
F volatile idle[] = {idle1, idle2, idle3, idle4};
int main(int argc, char**) {
    int s = 0;
    for (int i = 0; i < 1000; ++i) s += run1(i) + run2(i) + run3(i) + run4(i);
    if (argc > 5) s += idle1(s) + idle2(s) + idle3(s) + idle4(s);
    bool first = true;
    for (F r : run)
        for (F i : idle) first = first && reinterpret_cast<std::uintptr_t>(r) < reinterpret_cast<std::uintptr_t>(i);
    std::puts(first ? "all functions that ran come first" : "mixed");
    return s == 1;
}
