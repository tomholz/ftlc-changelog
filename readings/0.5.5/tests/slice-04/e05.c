#include <stdio.h>
#include <linux/magic.h>
#include <linux/fiemap.h>
#include <linux/aio_abi.h>
#include <linux/mempolicy.h>
#include <linux/taskstats.h>
#include <sys/xattr.h>
int main(void) {
  printf("%lx %lx\n", (unsigned long)TMPFS_MAGIC, (unsigned long)BTRFS_SUPER_MAGIC);
  printf("%d %d %d %d %d\n", FIEMAP_EXTENT_SHARED, IOCB_CMD_PWRITE, MPOL_BIND, TS_COMM_LEN, XATTR_CREATE);
}
