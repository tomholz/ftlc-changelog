constexpr __int128 shifted(int n) { return (__int128)1 << n; }
constexpr bool big = shifted(128) != 0;
int main() { return big ? 1 : 0; }
