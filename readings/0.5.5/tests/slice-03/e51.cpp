#include <cstdio>
struct S { template <class T> static int m; };
int n = sizeof(S::m<int>);
decltype(S::m<char>) k = 3;
template <class T> int S::m = T::nope;
int main() { std::printf("%d %d\n", n, k); }
