#include <cstdio>
struct A { int v; };
extern "C" A* get_it();
int main() { printf("%d\n", get_it()->v); }
