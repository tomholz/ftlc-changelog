#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
volatile int sink;
__attribute__((noinline)) void work(void) { ++sink; }
int main(void) {
    for (int i = 0; i < 7919; ++i) work();
    if (fork() == 0) exit(0);
    wait(0);
    return 0;
}
