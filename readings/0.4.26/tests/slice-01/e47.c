#define _GNU_SOURCE
#include <locale.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/socket.h>
int main(void) {
    printf("%x %d %d %d %d %d %x %d %d %d\n", TIOCSCTTY, LC_TIME_MASK, LC_COLLATE_MASK, LC_MONETARY_MASK, LC_MESSAGES_MASK,
           MADV_DONTFORK, PROT_GROWSDOWN, PF_NETLINK, PF_PACKET, SOL_IP);
}
