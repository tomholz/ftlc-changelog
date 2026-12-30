#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
static void look(const char* name, const char* proto) {
  struct servent* s = getservbyname(name, proto);
  if (s) printf("%s -> %s %d %s\n", name, s->s_name, ntohs((unsigned short)s->s_port), s->s_proto);
  else printf("%s -> none\n", name);
}
int main(void) {
  look("http", "tcp");
  look("www", "tcp");
  look("mysql", "tcp");
  look("ntp", "udp");
  struct addrinfo h, *r = 0;
  memset(&h, 0, sizeof h);
  h.ai_family = AF_INET, h.ai_socktype = SOCK_STREAM;
  int e = getaddrinfo("127.0.0.1", "imaps", &h, &r);
  printf("getaddrinfo %d port %d\n", e, e ? -1 : ntohs(((struct sockaddr_in*)r->ai_addr)->sin_port));
}
