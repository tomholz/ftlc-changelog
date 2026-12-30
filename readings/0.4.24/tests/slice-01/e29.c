#include <stdio.h>
typedef long long L;
L g1 __attribute__((vector_size(16))) __attribute__((aligned(64))) = {3, 4};
struct T { L a __attribute__((vector_size(16))) __attribute__((aligned(32))); L b; };
int main(void) {
    printf("%d %d %d\n", (int)sizeof g1, (int)sizeof(struct T), (int)g1[1]);
    return 0;
}
