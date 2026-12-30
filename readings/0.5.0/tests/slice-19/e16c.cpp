#include <algorithm>
#include <cstdio>
const int lo = 1, hi = 2;
auto& top() { return std::max(lo, hi); }
auto&& low() { return std::min(lo, hi); }
int main() { std::printf("%d %d\n", &top() == &hi, &low() == &lo); }
