#include <cstdio>
template <class... T> using Second = T...[(sizeof...(T) > 1) ? 1 : 0];
template <class... T> auto last(T... t) { return t...[sizeof...(t) - 1]; }
int main() { std::printf("%d %d\n", (int)sizeof(Second<int, char>), last(1, 2, 3)); }
