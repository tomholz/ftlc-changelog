constexpr __int128 negated(__int128 v) { return -v; }
constexpr __int128 least = -(((__int128)1 << 126) - 1 + ((__int128)1 << 126)) - 1;
constexpr bool negative = negated(least) < 0;
int main() { return negative ? 1 : 0; }
