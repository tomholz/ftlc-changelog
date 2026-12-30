#include <cstdio>
typedef unsigned __int128 u128;
constexpr unsigned long mix(unsigned long seed) {
    u128 x = seed;
    for (int i = 0; i < 1500000; ++i) x = ((x * 25214903917u + 11u) ^ (x >> 64)) % (((u128)1 << 90) - 33);
    return (unsigned long)x;
}
constexpr unsigned long value = mix(12345);
int main(int argc, char**) { std::printf("%lu %d\n", value, value == mix(12344 + argc)); }
