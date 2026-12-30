#include <cstdio>
namespace one { struct Item { int v; }; }
int other(one::Item* p);
int main() { one::Item i{1}; std::printf("%d\n", other(&i)); }
