#include <cstdio>
constexpr bool is_constant_evaluated() { return false; }
constexpr int pick() { return is_constant_evaluated() ? 1 : 2; }
int main() { constexpr int v = pick(); std::printf("%d\n", v); }
