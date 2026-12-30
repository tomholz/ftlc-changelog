#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
int main(void) {
  struct addrinfo h, *r = 0;
  memset(&h, 0, sizeof h);
  h.ai_family = AF_INET, h.ai_socktype = SOCK_STREAM, h.ai_flags = AI_CANONNAME;
  int e = getaddrinfo("localhost4", 0, &h, &r);
  printf("getaddrinfo %d %s\n", e, e ? "-" : r->ai_canonname);
  struct hostent* q = gethostbyname("localhost4");
  printf("gethostbyname %s\n", q ? q->h_name : "-");
}
