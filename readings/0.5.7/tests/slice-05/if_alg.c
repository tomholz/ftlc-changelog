#include <sys/socket.h>
#include <linux/if_alg.h>
#include <stdio.h>
int main(void) {
  struct sockaddr_alg a = {0};
  a.salg_family = AF_ALG;
  printf("%d %d %d\n", (int)sizeof a, (int)sizeof(struct af_alg_iv), a.salg_family);
}
