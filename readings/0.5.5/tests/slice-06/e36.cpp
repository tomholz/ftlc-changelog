// A program's operator for one std::chrono duration type, with an operand of another duration type.
#include <chrono>
#include <cstdio>
using ms = std::chrono::milliseconds;
int operator|(const ms& a, const ms& b) { return (int)(a.count() * 10000 + b.count()); }
int main() { std::printf("%d\n", std::chrono::seconds(1) | ms(5)); }
