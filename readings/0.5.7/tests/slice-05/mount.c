#include <errno.h>
#include <stdio.h>
#include <sys/mount.h>
int main(void) {
  int a = mount("none", "/no/such/dir", "tmpfs", 0, 0);
  int b = umount("/no/such/dir");
  int c = umount2("/no/such/dir", 0);
  printf("%d %d %d\n", a, b, c);
}
