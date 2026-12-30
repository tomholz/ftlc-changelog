#include <stdio.h>
int main(void) {
    printf("%d %d %d %d\n", __has_builtin(__builtin_isnanf), __has_builtin(__builtin_isinfl), __has_builtin(__builtin_finite), __has_builtin(__builtin_isnan));
    return 0;
}
