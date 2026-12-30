#define _GNU_SOURCE
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <unistd.h>
int main(void) {
  char b[4] = {0};
  struct stat64 st, s2;
  struct statfs64 fs;
  int fd = open64("t64.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600);
  if (fd < 0) return 1;
  printf("%d\n", ftruncate64(fd, 100));
  printf("%d\n", (int)pwrite64(fd, "abc", 3, 10));
  int k = (int)pread64(fd, b, 3, 10);
  printf("%d %s\n", k, b);
  printf("%d\n", (int)lseek64(fd, 0, SEEK_END));
  int r = fstat64(fd, &st);
  printf("%d %d\n", r, (int)st.st_size);
  r = stat64("t64.tmp", &s2);
  printf("%d %d\n", r, (int)(s2.st_ino == st.st_ino));
  printf("%d\n", fstatfs64(fd, &fs));
  char* m = (char*)mmap64(0, 100, PROT_READ, MAP_PRIVATE, fd, 0);
  printf("%c\n", m == MAP_FAILED ? '?' : m[10]);
  DIR* d = opendir(".");
  struct dirent64* e = readdir64(d);
  printf("%d\n", e != 0);
  closedir(d);
  unlink("t64.tmp");
}
