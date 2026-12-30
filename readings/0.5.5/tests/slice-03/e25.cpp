#include <cstdio>
#include <string>
struct Other { int size() const { return 99; } };
struct D : std::string, Other {};
int main() { D d; std::printf("%d\n", (int)d.size()); }
