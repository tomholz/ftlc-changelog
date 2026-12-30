#define __STDC_WANT_IEC_60559_TYPES_EXT__
#include <float.h>
#include <stdio.h>
int other(void);
int main(void) {
    printf("%d\n", FLT32_DIG);
    return other();
}
