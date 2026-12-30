#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
int main(void) {
  const char* t[] = {"::", "::1", "::1.2.3.4", "::ffff:1.2.3.4"};
  for (int i = 0; i < 4; i++) {
    struct in6_addr a;
    inet_pton(AF_INET6, t[i], &a);
    printf("%d", !!IN6_IS_ADDR_V4COMPAT(&a));
  }
  printf("\n");
}
