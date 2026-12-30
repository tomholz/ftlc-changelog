#include <cstdio>
namespace lib { struct X {}; template <int I> int pick(X) { return I; } }
template <class T> int pick(T) { return -1; }
int main() { std::printf("%d %d\n", pick<3>(lib::X{}), pick<int>(4)); }
