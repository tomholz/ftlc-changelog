#include <stdio.h>
__attribute__((noinline)) int sum(int n) {
    int a[4] = {0, 0, 0, 0};
    for (int i = 0, j = n; i < j; i += 1 << 20, --j) a[(int)((unsigned)i * 4096u)] += 1;
    return a[0] + a[1] + a[2] + a[3];
}
int main(void) {
    printf("%d\n", sum(5 << 20));
    return 0;
}
