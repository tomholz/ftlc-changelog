#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
int main(void) {
  struct timeval tv[2] = {{1000, 0}, {2000, 0}};
  struct stat st;
  int fd = open("file.tmp", O_CREAT | O_RDWR, 0600);
  int a = futimes(fd, tv);
  fstat(fd, &st);
  printf("futimes %d %ld\n", a, (long)st.st_mtime);
  tv[1].tv_sec = 3000;
  a = futimesat(AT_FDCWD, "file.tmp", tv);
  fstat(fd, &st);
  printf("futimesat %d %ld\n", a, (long)st.st_mtime);
  symlink("file.tmp", "link.tmp");
  tv[1].tv_sec = 4000;
  a = lutimes("link.tmp", tv);
  lstat("link.tmp", &st);
  printf("lutimes %d link %ld", a, (long)st.st_mtime);
  fstat(fd, &st);
  printf(" file %ld\n", (long)st.st_mtime);
}
