#include <cstdio>
int main(int argc, char**) {
    volatile int a = -argc, b = argc * 255;
    volatile long c = -(long)argc << 40;
    unsigned __int128 w = (unsigned __int128)argc << 100;
    std::printf("%d %d %d ", __builtin_clrsbg(+a), __builtin_clrsbg(+b), __builtin_clrsbg(+c));
    std::printf("%d %d %d %d\n", __builtin_clzg(w), __builtin_ctzg(w), __builtin_popcountg(w - 1), __builtin_parityg(w - 1));
}
