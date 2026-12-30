#include <cstdio>
struct X { operator __int128() const { return 7; } };
struct Y { operator int() const { return 8; } };
int main() { X x; Y y; std::printf("%d %d %d\n", (int)(__int128)x, (int)(__int128)y, (int)(unsigned __int128)y); }
