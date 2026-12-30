#include <stdio.h>
#include <sys/syscall.h>
int main(void) {
    printf("%d %d %d %d\n", SYS_prctl, SYS_seccomp, SYS_membarrier, SYS_clone3);
    printf("%d %d %d %d\n", __NR_prctl, __NR_openat, __NR_eventfd2, __NR_rt_tgsigqueueinfo);
    return 0;
}
