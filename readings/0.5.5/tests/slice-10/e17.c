#include <errno.h>
#include <ftw.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
static int seen(const char* p, const struct stat* s, int t) {
  (void)s;
  if (t != FTW_D) printf("called for %s\n", p);
  return 0;
}
int main(void) {
  mkdir("dir", 0755);
  if (symlink("loop", "dir/loop")) return 1;
  int r = ftw("dir", seen, 5);
  printf("%d %d\n", r, r < 0 && errno == ELOOP);
  return 0;
}
