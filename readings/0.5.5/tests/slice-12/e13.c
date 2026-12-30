#include <ifaddrs.h>
#include <stdio.h>
#include <sys/socket.h>
int main(void) {
  struct sockaddr s = {0};
  struct ifaddrs a = {0};
  a.ifa_broadaddr = &s;
  printf("%d\n", a.ifa_dstaddr == &s);
}
