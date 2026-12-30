#include <stdio.h>
#include <linux/futex.h>
int main(void) { printf("%d %d %d %u\n", FUTEX_WAIT_REQUEUE_PI, FUTEX_CMD_MASK, FUTEX_LOCK_PI_PRIVATE, (unsigned)FUTEX_WAITERS); return 0; }
