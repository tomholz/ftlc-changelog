#include <stdio.h>
#include <string.h>
#include <stdint.h>
/* prints a hash of many formatted doubles: every result must stay the same */
int main(void) {
  uint64_t s = 88172645463325252ull, h = 1469598103934665603ull;
  static const char conv[] = "egEGf";
  char f[16], b[512];
  long n = 0;
  for (int i = 0; i < 60000; i++) {
    s ^= s << 13, s ^= s >> 7, s ^= s << 17;
    double d;
    uint64_t bits = s;
    if (i % 3 == 1) d = (double)(s >> 40) / 64.0;
    else if (i % 3 == 2) d = (double)(int64_t)(s >> 20) * 1e-9;
    else memcpy(&d, &bits, 8);
    if (d != d || d - d != 0) continue;
    for (int c = 0; c < 5; c++) {
      if (c == 4 && (d > 1e15 || d < -1e15)) continue;
      snprintf(f, sizeof f, "%%.%d%c", (int)(s >> 50) % 20, conv[c]);
      snprintf(b, sizeof b, f, d);
      for (char* p = b; *p; p++) h = (h ^ (unsigned char)*p) * 1099511628211ull;
      n++;
    }
  }
  printf("%ld %016llx\n", n, (unsigned long long)h);
  printf("%.0e %.0g %.1e %.17e %.17g %g\n", 2.5, 0.5, 0.25, 0.1, 5e-324, 9.9999995e5);
}
