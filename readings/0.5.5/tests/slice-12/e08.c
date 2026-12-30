#include <errno.h>
#include <stdio.h>
int main(void) {
  char small[4];
  FILE* f = fmemopen(small, sizeof small, "w");
  int put = fputs("0123456789", f) >= 0;
  errno = 0;
  int r = fclose(f);
  printf("fputs ok=%d fclose=%d enospc=%d\n", put, r, errno == ENOSPC);
}
