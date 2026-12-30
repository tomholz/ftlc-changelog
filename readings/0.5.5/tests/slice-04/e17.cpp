#include <stdio.h>
#ifndef __has_builtin
#define __has_builtin(x) 0
#endif
int main() {
  printf("%d %d %d %d\n", !!__has_builtin(__remove_cv), !!__has_builtin(__remove_reference),
         !!__has_builtin(__remove_cvref), !!__has_builtin(__remove_pointer));
}
