#include <cstdio>
template <class T> concept C = sizeof(T) == 4;
template <class T> requires C<T> int f(T);
template <class T> requires C<T> int f(T);
int g() { return f(3); }
template <class T> requires C<T> int f(T x) { return x + 1; }
int main() { printf("%d %d\n", g(), f(5)); }
