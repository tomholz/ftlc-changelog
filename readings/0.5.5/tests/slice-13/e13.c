#include <mntent.h>
#include <stdio.h>
#include <unistd.h>
int main(void) {
  char src[] = "/dev/x", dir[] = "/mnt/my disk\\a", type[] = "ext4", opts[] = "rw";
  struct mntent m = {src, dir, type, opts, 0, 0}, *r;
  char line[200];
  FILE* f = setmntent("mtab.tmp", "w+");
  if (!f) return 1;
  printf("%d\n", addmntent(f, &m));
  rewind(f);
  if (fgets(line, sizeof line, f)) fputs(line, stdout);
  rewind(f);
  r = getmntent(f);
  printf("%s|%s\n", r ? r->mnt_dir : "-", r ? r->mnt_type : "-");
  endmntent(f);
  unlink("mtab.tmp");
}
