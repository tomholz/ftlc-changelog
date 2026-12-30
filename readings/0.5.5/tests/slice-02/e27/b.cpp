#include <cstdio>
template <int N> int get(int x);
template <class T> int get(int x);
int main() { printf("%d %d\n", get<5>(1), get<double>(1)); }
