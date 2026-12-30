#include <glob.h>
#include <stdio.h>
#include <sys/stat.h>
int main(void) {
  mkdir("dir", 0755);
  fclose(fopen("dir/one", "w"));
  glob_t g;
  int r = glob("dir\\/o*", 0, NULL, &g);
  printf("%d", r);
  if (!r) printf(" %d %s", (int)g.gl_pathc, g.gl_pathv[0]);
  printf("\n");
  return 0;
}
