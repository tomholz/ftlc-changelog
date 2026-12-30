#include <stdio.h>
#include <linux/if_alg.h>
int main(void) { printf("%d %d %d\n", ALG_SET_KEY, ALG_SET_IV, ALG_OP_ENCRYPT); return 0; }
