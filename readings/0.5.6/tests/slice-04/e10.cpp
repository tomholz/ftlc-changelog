#include <cstdio>
struct C { operator int() const { return 1; } };
int a(int&&) { return 1; }
int a(const int&) { return 2; }
int main() { printf("%d\n", a({C()})); }
