#include <cstdio>
#include <numeric>
template <class T> concept Mid = requires(T* p) { std::midpoint(p, p); };
int main() { std::printf("%d %d %d\n", Mid<int>, Mid<void>, Mid<int()>); }
