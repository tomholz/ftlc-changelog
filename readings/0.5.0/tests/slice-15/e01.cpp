#include <stdio.h>
#define TEXT(x) #x
int main() {
    puts(TEXT(1'+'));
    puts(TEXT(0x1f'('));
    return 0;
}
