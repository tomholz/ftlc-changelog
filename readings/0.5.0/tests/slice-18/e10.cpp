#include <cstdio>
#include <climits>
using I = __int128;
constexpr I low = -(I(1) << 126) - (I(1) << 126);
constexpr I up = -low;
int main() { std::printf("%d\n", up < 0); }
