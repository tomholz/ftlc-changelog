#include <stdio.h>
enum kind { A = 1, B = 2 };
typedef unsigned char kind;
enum kind g(void) { return B; }
int main(void) {
    kind k = 7;
    enum kind e = B;
    printf("%d %d %d %d\n", (int)sizeof(k), (int)sizeof(e), (int)e, (int)g());
    return 0;
}
