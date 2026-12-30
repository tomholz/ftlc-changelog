#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
int main(void) {
  struct sockaddr_in a = {0};
  a.sin_family = AF_INET, a.sin_port = htons(80);
  a.sin_addr.s_addr = htonl(0x7f000001);
  int flags[] = {0, NI_NAMEREQD, NI_NUMERICHOST | NI_NUMERICSERV};
  for (int i = 0; i < 3; i++) {
    char host[128] = "-", serv[64] = "-";
    int r = getnameinfo((struct sockaddr*)&a, sizeof a, host, sizeof host, serv, sizeof serv, flags[i]);
    printf("%d %s %s\n", r, host, serv);
  }
}
