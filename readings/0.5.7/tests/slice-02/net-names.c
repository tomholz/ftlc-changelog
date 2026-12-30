#include <stdio.h>
#include <netinet/in.h>
#include <netinet/ip.h>
int main(void) {
    printf("%d %d %d %d\n", IPTOS_LOWDELAY, IPTOS_DSCP_EF, IPTOS_ECN(0xb9), IPTOS_DSCP(0xb9));
    printf("%d %d %d\n", IP_ADD_SOURCE_MEMBERSHIP, IP_BLOCK_SOURCE, MCAST_JOIN_SOURCE_GROUP);
    return 0;
}
