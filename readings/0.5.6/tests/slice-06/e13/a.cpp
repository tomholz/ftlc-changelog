unsigned scan(unsigned x) { return x ? __builtin_ctz(x) : 32; }
unsigned scan2(unsigned x) { return (unsigned)__builtin_ctzll((unsigned long long)x); }
#include <bit>
int scan3(unsigned x) { return std::countr_zero(x); }
