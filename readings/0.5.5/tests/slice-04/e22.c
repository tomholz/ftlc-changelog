#include <stdio.h>
#include <netinet/tcp.h>
#include <sys/wait.h>
int main(void) { printf("%d %d %d %d\n", TCP_ESTABLISHED, TCP_LISTEN, P_ALL, P_PIDFD); }
