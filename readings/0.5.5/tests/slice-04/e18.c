#include <stdio.h>
int main(void) {
  printf("%d %d\n", !!__has_builtin(__builtin_isfpclass), !!__has_builtin(__builtin_assoc_barrier));
}
