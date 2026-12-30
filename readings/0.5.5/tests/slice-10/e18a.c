#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
int main(void) {
  struct servent *s = getservbyport(htons(80), "tcp"), one, *r;
  printf("%s\n", s ? s->s_name : "none");
  char buf[1024];
  if (!getservbyname_r("https", "tcp", &one, buf, sizeof buf, &r) && r) printf("%d %s\n", ntohs(r->s_port), r->s_proto);
  if (!getservbyport_r(htons(22), "tcp", &one, buf, sizeof buf, &r) && r) printf("%s\n", r->s_name);
  return 0;
}
