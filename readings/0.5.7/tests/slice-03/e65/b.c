#include <stdio.h>
struct A { int x; int more; };
int show(struct A* a, int k);
int (*pick(void))(struct A*, int);
int main(void) {
    struct A a = {4, 5};
    int (*f)(struct A*, int) = show;
    printf("%d %d %d\n", f(&a, 1), pick()(&a, 2), f == pick());
    return 0;
}
