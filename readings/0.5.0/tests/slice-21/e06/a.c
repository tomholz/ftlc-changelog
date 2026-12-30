#include <stdio.h>
static const unsigned char head[] = {
#embed "big.bin" limit(4)
};
int main(void) { printf("%zu %d\n", sizeof head, head[0]); }
