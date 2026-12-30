#include <cstdio>
enum class E { A = 5 };
template <class T, class U> T conv(U u) { return (T)u; }
struct Z { explicit operator __int128() const { return 3; } explicit operator long() const { return 4; } };
int main() { std::printf("%d %d %d %d\n", (int)(__int128)E::A, (int)conv<__int128>(2.5), (int)conv<unsigned __int128>(E::A), (int)conv<__int128>(Z{})); }
