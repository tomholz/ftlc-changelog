#include <linux/rtnetlink.h>
#include <linux/input.h>
#include <stdio.h>
int main(void) {
    printf("%d %d %d\n", (int)sizeof(struct nlmsghdr), (int)NLMSG_LENGTH(4), (int)RTA_LENGTH(4));
    return 0;
}
