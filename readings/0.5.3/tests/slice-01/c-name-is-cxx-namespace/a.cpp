#include <cstdio>
namespace util { int one() { return 1; } }
extern "C" int two(void);
int main() { std::printf("%d %d\n", util::one(), two()); }
