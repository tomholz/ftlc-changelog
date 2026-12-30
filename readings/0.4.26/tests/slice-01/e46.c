#include <asm/unistd.h>
#include <linux/perf_event.h>
#include <stdio.h>
#include <sys/personality.h>
#include <sys/syscall.h>
int main(void) {
    struct perf_event_attr a = {0};
    a.type = PERF_TYPE_HARDWARE; a.config = PERF_COUNT_HW_INSTRUCTIONS; a.size = PERF_ATTR_SIZE_VER0;
    printf("%d %d %x %lx %d\n", (int)SYS_perf_event_open, __NR_personality, (unsigned)ADDR_NO_RANDOMIZE, (unsigned long)PERF_EVENT_IOC_ID, (int)a.config);
}
