#include <netinet/in.h>
#include <stdio.h>
int main(void) {
  struct in6_addr a = {{{0xff, 0x02}}};
  printf("%d %d %d %d %d\n", !!IN6_IS_ADDR_MC_NODELOCAL(&a), !!IN6_IS_ADDR_MC_LINKLOCAL(&a), !!IN6_IS_ADDR_MC_SITELOCAL(&a),
         !!IN6_IS_ADDR_MC_ORGLOCAL(&a), !!IN6_IS_ADDR_MC_GLOBAL(&a));
  return 0;
}
