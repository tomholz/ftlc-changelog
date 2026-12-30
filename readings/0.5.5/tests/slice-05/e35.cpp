#include <cstdio>
struct P { int n; };
template <class T, int N> P v{N};
template <class T> int w = 1;
struct S { template <class T> static inline int m = 2; };
template <auto* X> void show() { puts(__PRETTY_FUNCTION__); }
template <auto& X> void showr() { puts(__PRETTY_FUNCTION__); }
int main() { show<&v<int, 3>>(); show<&w<char>>(); showr<S::m<long>>(); }
