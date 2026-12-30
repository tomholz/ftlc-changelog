#include <stdio.h>
static const unsigned char b[] = {
#embed <blob.bin>
};
int main(void) { printf("%d %d\n", (int)sizeof b, b[0]); }
