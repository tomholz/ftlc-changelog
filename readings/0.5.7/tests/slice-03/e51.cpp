#include <cstdio>
#include <functional>
#include <string>
using Fp = int (*)(int);
struct S { operator Fp() const { return [](int v) { return v; }; } };
int f(const std::function<void(std::string)>&) { return 1; }
int f(Fp) { return 2; }
int g(const std::function<void(std::string)>&) { return 1; }
int g(const std::function<int(int)>&) { return 2; }
int main() { std::printf("%d %d\n", g(S{}), f(S{})); }
