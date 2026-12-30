#include <cstdio>
struct Log { void at() { std::printf("%d\n", __FILE__[0] != 0); } };
void other();
int main() { Log().at(); other(); }
