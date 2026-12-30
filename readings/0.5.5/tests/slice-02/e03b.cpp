#include <cstdio>
template <class... T> struct L { using second = T...[1]; T...[0] first; };
int main() { L<int, double, char> l{4}; L<int, double, char>::second d = 2.5; printf("%d %.1f\n", l.first, d); }
