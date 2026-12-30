#include <cstdio>
template <int N> int v(N);
template <int N> const int w(-N);
template <class T, T N> T u(N);
int main() { std::printf("%d %d %d\n", v<4>, w<5>, u<int, 6>); }
