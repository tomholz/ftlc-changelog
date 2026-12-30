#include <cstdio>
void Shape() { std::puts("function"); }
int other();
int main() { Shape(); std::printf("%d\n", other()); }
