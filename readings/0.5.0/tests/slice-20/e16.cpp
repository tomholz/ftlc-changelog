#include <cstdio>
constexpr unsigned f() { int x = 1; return *reinterpret_cast<unsigned*>(&x); }
constexpr unsigned v = f();
int main() { std::printf("%u\n", v); }
