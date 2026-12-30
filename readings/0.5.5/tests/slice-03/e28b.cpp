#include <cstdio>
template <class... T> using Second = T...[1];
template <class... T> auto first(T... t) { return t...[0]; }
int main() { std::printf("%d %d\n", (int)sizeof(Second<int, char>), first(1, 2, 3)); }
