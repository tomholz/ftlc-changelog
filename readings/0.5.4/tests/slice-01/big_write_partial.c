#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
static char big[300001];
static void on_alarm(int s) { (void)s; }
int main(void) {
    memset(big, 'x', 300000);
    int p[2]; if (pipe(p)) return 9;
    pid_t c = fork();
    if (c == 0) {
        close(p[0]); dup2(p[1], 1); close(p[1]);
        struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_handler = on_alarm; sa.sa_flags = SA_RESTART;
        sigaction(SIGALRM, &sa, 0); alarm(1);
        printf("%s", big); fflush(stdout); _exit(0);
    }
    close(p[1]); sleep(2);
    static char b[4096]; long n = 0, r;
    while ((r = read(p[0], b, sizeof b)) > 0) n += r;
    waitpid(c, 0, 0);
    printf("%ld\n", n);
}
