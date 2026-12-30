#include <stdio.h>
#include <linux/rtnetlink.h>
#ifndef NLM_F_DUMP
#error NLM_F_DUMP is not a macro
#endif
#ifdef IFLA_IFNAME
#error IFLA_IFNAME is an enumerator, not a macro
#endif
int main(void) {
  printf("%d %d %d %d\n", RTM_GETLINK, NLM_F_REQUEST | NLM_F_DUMP, IFLA_IFNAME, RTA_GATEWAY);
  printf("%d %d %d\n", (int)NLMSG_LENGTH(5), (int)NLMSG_SPACE(5), (int)RT_TABLE_MAIN);
}
