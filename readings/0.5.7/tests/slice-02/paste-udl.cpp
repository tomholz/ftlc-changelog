#include <cstdio>
#define JOIN(a, b) a##b
constexpr int JOIN(operator""_k, m)(unsigned long long v) { return int(v) * 1000; }
int main() { printf("%d\n", 3_km); }
