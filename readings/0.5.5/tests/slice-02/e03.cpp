#include <cstdio>
template <class... T> auto second(T... v) { return v...[1]; }
int main() { printf("%.1f\n", second(1, 2.5, 'c')); }
