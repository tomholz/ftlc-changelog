#include <stdio.h>
#include <sys/mount.h>
int main(void) { printf("%d %d %d %d\n", MS_RDONLY, MS_BIND | MS_REC, MNT_DETACH, UMOUNT_NOFOLLOW); }
