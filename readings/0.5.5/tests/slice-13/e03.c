#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
int main(void) {
  struct addrinfo h, *r = 0;
  memset(&h, 0, sizeof h);
  h.ai_family = AF_UNIX;
  int e = getaddrinfo("127.0.0.1", "80", &h, &r);
  printf("%d %d\n", e, e == EAI_FAMILY);
}
