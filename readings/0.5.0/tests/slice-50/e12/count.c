#include <stdio.h>
#include <string.h>
/* says which of the given 64-bit counter values are in the file */
int main(int argc, char** argv) {
  static char b[1 << 22];
  FILE* f = fopen(argv[1], "rb");
  if (!f) { puts("no profile"); return 0; }
  long n = (long)fread(b, 1, sizeof b, f);
  for (int i = 2; i < argc; i++) {
    unsigned long long v = 0, w;
    for (char* p = argv[i]; *p; p++) v = v * 10 + (unsigned)(*p - '0');
    int found = 0;
    for (long k = 0; k + 8 <= n; k++) memcpy(&w, b + k, 8), found |= w == v;
    printf("%s %s\n", argv[i], found ? "found" : "not found");
  }
  fclose(f);
}
