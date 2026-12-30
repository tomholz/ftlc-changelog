#include <cstdio>
constexpr long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
constexpr long value = fib(45);
int main() { std::printf("%ld\n", value); }
