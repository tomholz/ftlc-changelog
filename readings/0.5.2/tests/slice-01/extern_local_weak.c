#include <stdio.h>
int main(void) { extern int maybe __attribute__((weak)); printf("%d\n", &maybe == 0); }
