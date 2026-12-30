// Explicit specialisations of a constant static data member template that are declared first and defined later.
#include <cstdio>
struct S { template <class T> static const int v; };
template <class T> const int S::v = 1;
template <> const int S::v<int>;
template <> const int S::v<char>;
template <> const int S::v<int> = 33;
template <> const int S::v<char> = 44;
int main() { std::printf("%d %d %d\n", S::v<int>, S::v<char>, S::v<long>); }
