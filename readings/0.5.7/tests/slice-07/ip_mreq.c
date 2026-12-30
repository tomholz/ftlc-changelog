#include <netinet/in.h>
#include <stddef.h>
#include <stdio.h>
int main(void) {
  printf("%d %d %d %d %d\n", (int)sizeof(struct ip_mreqn), (int)sizeof(struct ip_mreq_source),
         (int)offsetof(struct ip_mreq_source, imr_sourceaddr), (int)sizeof(struct group_req), (int)sizeof(struct group_source_req));
  return 0;
}
