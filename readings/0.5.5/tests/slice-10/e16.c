#include <ftw.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
static int seen(const char* p, const struct stat* s, int t) {
  (void)s;
  if (t != FTW_D) printf("%s ns %d\n", p, t == FTW_NS);
  return 0;
}
int main(void) {
  mkdir("dir", 0755);
  if (symlink("nowhere", "dir/link")) return 1;
  printf("%d\n", ftw("dir", seen, 5));
  return 0;
}
