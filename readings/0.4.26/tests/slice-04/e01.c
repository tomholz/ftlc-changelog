#define _GNU_SOURCE
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
static int keep(const struct dirent *e) { return e->d_name[0] == 'f'; }
int main(void) {
  char t[] = "scandir-XXXXXX";
  if (!mkdtemp(t) || chdir(t)) return 2;
  const char *names[] = {"f10", "f9", "g1", "f1"};
  for (int i = 0; i < 4; ++i) fclose(fopen(names[i], "w"));
  struct dirent **v;
  int n = scandir(".", &v, keep, alphasort);
  printf("%d", n);
  for (int i = 0; i < n; ++i) printf(" %s", v[i]->d_name);
  n = scandir(".", &v, keep, versionsort);
  for (int i = 0; i < n; ++i) printf(" %s", v[i]->d_name);
  printf(" %d\n", scandir("./missing", &v, 0, 0));
  for (int i = 0; i < 4; ++i) unlink(names[i]);
  return 0;
}
