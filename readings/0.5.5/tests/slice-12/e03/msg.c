#include <string.h>
int message(char* buf, unsigned long n) {
  int r = strerror_r(2, buf, n);
  return r;
}
