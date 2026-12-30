#include <stdio.h>
#include <sys/syscall.h>
int main(void) {
    printf("%d %d %d %d %d\n", (int)SYS_renameat2, (int)__NR_dup3, (int)SYS_copy_file_range, (int)SYS_preadv2, (int)SYS_pwritev2);
    printf("%d %d %d %d\n", (int)SYS_setxattr, (int)SYS_getxattr, (int)SYS_capget, (int)SYS_capset);
    printf("%d %d %d %d %d %d\n", (int)SYS_setuid, (int)SYS_setgid, (int)SYS_setgroups, (int)SYS_get_mempolicy, (int)SYS_set_mempolicy, (int)SYS_mbind);
    printf("%d %d %d %d %d\n", (int)SYS_io_setup, (int)SYS_io_destroy, (int)SYS_io_getevents, (int)SYS_io_submit, (int)SYS_io_cancel);
}
