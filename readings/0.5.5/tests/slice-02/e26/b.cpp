#include <cstdio>
template <class T> struct Box { T v; int twice(); };
extern template struct Box<int>;
int main() { Box<int> b{4}; printf("%d\n", b.twice()); }
