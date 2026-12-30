#include <netinet/in.h>
#include <stdio.h>
int main(void) {
    struct sockaddr_in6 s = {0};
    s.sin6_addr = in6addr_loopback;
    printf("%d %d %d\n", IN6_IS_ADDR_LOOPBACK(&s.sin6_addr) != 0, IN6_IS_ADDR_UNSPECIFIED(&in6addr_any) != 0, s.sin6_addr.s6_addr[15]);
}
