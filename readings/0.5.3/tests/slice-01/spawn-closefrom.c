#define _GNU_SOURCE
#include <fcntl.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
extern char** environ;
int main(void) {
    int fd = open("/dev/null", O_RDONLY), pid, st = 0;
    dup2(fd, 9);
    posix_spawn_file_actions_t fa; posix_spawn_file_actions_init(&fa);
    printf("%d ", posix_spawn_file_actions_addclosefrom_np(&fa, 3));
    char* argv[] = {"sh", "-c", "test -e /proc/self/fd/9 && exit 1; exit 4", 0};
    printf("%d ", posix_spawn(&pid, "/bin/sh", &fa, 0, argv, environ));
    waitpid(pid, &st, 0); printf("%d\n", WEXITSTATUS(st));
}
