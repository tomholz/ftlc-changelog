#include <net/if.h>
#include <stdio.h>
#include <string.h>
int main(void) {
  struct ifreq r;
  struct ifconf c;
  struct ifmap m;
  memset(&r, 0, sizeof r), memset(&c, 0, sizeof c), memset(&m, 0, sizeof m);
  strcpy(r.ifr_name, "lo");
  r.ifr_mtu = 1500;
  c.ifc_req = &r;
  printf("%zu %zu %zu %s %d %d\n", sizeof r, sizeof c, sizeof m, r.ifr_name, r.ifr_ifindex, c.ifc_buf == (char*)&r);
}
