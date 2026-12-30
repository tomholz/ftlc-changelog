#define _GNU_SOURCE
#include <stdio.h>
#include <sched.h>
#include <time.h>
#include <spawn.h>
#include <sys/statvfs.h>
#include <linux/futex.h>
int main(void) {
  printf("%x %x %x\n", CLONE_NEWNS, CLONE_NEWUSER, CLONE_THREAD);
  printf("%d %d %d %d %d\n", TIMER_ABSTIME, POSIX_SPAWN_USEVFORK, ST_NOEXEC, FUTEX_REQUEUE, FUTEX_LOCK_PI);
}
