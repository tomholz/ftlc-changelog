#include <cstdio>
enum class E { a = 3 };
int operator+(__int128 x, E e) { return (int)x * 10 + (int)e; }
enum F { f = 2 };
int operator*(F, __int128) { return 77; }
int main() { __int128 v = 4; printf("%d %d\n", (int)(v + E::a), (int)(f * v)); }
