#include <stdio.h>
extern inline __attribute__((gnu_inline)) int f(int n) {
    if (n > 3) goto done;
    { int a[n + 1]; a[0] = 5; n = a[0]; }
done:
    return n;
}
int f(int n) {
    int r = 0;
again:
    { int a[n + 1]; a[n] = n; r += a[n]; if (--n > 0) goto again; }
    goto done;
done:
    return r + 100;
}
int main(void) { int (*volatile p)(int) = f; printf("%d\n", p(3)); }
