#include <cstdio>
struct A { int v; };
static int get(A* a) { return a->v; }
static int other(void*) { return -1; }
int main(int c, char**) { A a{5}; int (*p)(void*) = c > 5 ? other : reinterpret_cast<int (*)(void*)>(get); int (*q)(const A*) = reinterpret_cast<int (*)(const A*)>(get); printf("%d %d\n", p(&a), q(&a)); }
