#include <cstdio>
template <class T> struct B { int ok() { return 1; } int no() = delete; };
template <class T> int f(T) { return 2; }
template <> int f(char) = delete;
template struct B<int>;
template int f<int>(int);
template <class T> int g(T) = delete;
template int g<int>(int);
int main() { printf("%d %d\n", B<int>().ok(), f(1)); }
