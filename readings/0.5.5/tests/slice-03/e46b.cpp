#include <cstdio>
int f(auto x) { return [](auto a, decltype(sizeof(a)) b = [](auto c) { return sizeof c; }(2.0)) { return sizeof a * 10 + b; }(x); }
int g(auto a, auto b, int n = [](auto c, auto d) { return (int)(sizeof c * 10 + sizeof d); }(1.0, 'x')) { return n * 100 + sizeof a * 10 + sizeof b; }
int main() { std::printf("%d %d\n", f('a'), g((short)1, 1)); }
