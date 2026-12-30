#include <stdio.h>
extern "C" int describe(char* b);
int main() { char b[64] = ""; int r = describe(b); printf("%d %s\n", r, b); }
