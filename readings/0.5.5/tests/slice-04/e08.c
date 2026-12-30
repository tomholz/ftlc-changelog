#include <stdio.h>
#include <sys/socket.h>
int main(void) {
  printf("%d %d %d %d\n", AF_VSOCK, PF_CAN, SOL_NETLINK, SOCK_RDM);
  printf("%d %d %d %d\n", SO_MARK, SO_PASSCRED, SO_ACCEPTCONN, MSG_ERRQUEUE);
}
