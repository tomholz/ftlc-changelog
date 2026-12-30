#include <cstdio>
#define ID(x) x
#define OPEN ID (
int main() {
    int v = OPEN
#if 1
    41
#else
    7
#endif
    + 1 );
    printf("%d\n", v);
}
