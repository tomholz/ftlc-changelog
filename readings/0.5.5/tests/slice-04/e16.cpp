#include <stdio.h>
int main() {
#ifdef __cpp_deleted_function
  printf("%ld\n", long(__cpp_deleted_function));
#else
  puts("not defined");
#endif
}
