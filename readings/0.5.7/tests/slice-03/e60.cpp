#include <cstdio>
struct S { template <class T> static int v; };
template <class T> int S::v = 1;
template <> int S::v<int>;
template <> int S::v<int> = 5;
template <> int S::v<char>;
int use() { return S::v<char>; }
template <> int S::v<char> = 6;
int main() { std::printf("%d %d %d\n", S::v<int>, use(), S::v<long>); }
