#include <link.h>
#include <stdio.h>
static int show(struct dl_phdr_info* i, size_t n, void* data) {
  int load = 0;
  for (int k = 0; k < i->dlpi_phnum; ++k) load += i->dlpi_phdr[k].p_type == PT_LOAD;
  *(int*)data += load > 0 && n >= sizeof *i;
  return 1;
}
int main() {
  int seen = 0;
  int r = dl_iterate_phdr(show, &seen);
  printf("%d %d\n", r, seen);
}
