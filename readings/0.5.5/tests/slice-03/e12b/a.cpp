#include <cstdio>
namespace N { template <class T> void Shape(T) { std::puts("template"); } void Size(int) { std::puts("size"); } }
int other();
int main() { N::Shape(1); N::Size(2); std::printf("%d\n", other()); }
