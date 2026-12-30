#include <linux/aio_abi.h>
#include <linux/capability.h>
#include <linux/fiemap.h>
#include <linux/hidraw.h>
#include <linux/input.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <linux/taskstats.h>
#include <stdio.h>
int main(void) {
    printf("%zu %zu %zu %zu %zu %zu %zu %zu %zu %zu\n", sizeof(struct nlmsghdr), sizeof(struct rtmsg), sizeof(struct ifinfomsg),
           sizeof(struct input_event), sizeof(struct ff_effect), sizeof(struct iocb), sizeof(struct fiemap_extent),
           sizeof(struct hidraw_devinfo), sizeof(struct __user_cap_data_struct), sizeof(struct sockaddr_nl));
    printf("%zu\n", sizeof(struct ndmsg));
    return 0;
}
