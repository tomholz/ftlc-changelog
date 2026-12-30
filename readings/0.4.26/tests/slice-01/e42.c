#include <stdio.h>
enum { K = 1 };
struct T { char c; };
int main(void) {
    int r = 0;
    if (sizeof(enum { K = 2 })) r = K;
    while (sizeof(struct T { int x[10]; }) && r < 5) r += 3;
    switch (sizeof(enum { K = 3 })) { default: r += K; }
    printf("%d %d %d\n", r, K, (int)sizeof(struct T));
}
