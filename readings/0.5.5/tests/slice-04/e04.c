#include <stdio.h>
#include <linux/capability.h>
int main(void) {
  printf("%d %d %d %x\n", CAP_NET_ADMIN, CAP_SYS_ADMIN, CAP_TO_INDEX(CAP_BPF), CAP_TO_MASK(CAP_KILL));
}
