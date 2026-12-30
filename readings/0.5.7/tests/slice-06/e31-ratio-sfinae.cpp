#include <cstdio>
#include <ratio>
struct Fake { static constexpr long num = 1, den = 2; };
template <class A> concept Add = requires { typename std::ratio_add<A, std::ratio<1, 2>>; };
int main() { std::printf("%d %d\n", Add<std::ratio<1, 3>>, Add<Fake>); }
