#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <sys/socket.h>
int main(void) {
  unsigned char a[4] = {127, 0, 0, 1};
  struct hostent* q = gethostbyaddr(a, 4, AF_INET);
  printf("%s\n", q ? q->h_name : "-");
  printf("%s\n", hstrerror(1));
}
