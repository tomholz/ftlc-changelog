#include <stdio.h>
int main(void) {
    int a = 0, b = 0;
    __asm__(".if 0\n movl $1, %0\n .elseif 0\n movl $2, %0\n .else\n movl $3, %0\n .endif" : "=r"(a));
    __asm__(".if 0\n movl $1, %0\n .elseif 0\n movl $2, %0\n .elseif 1\n movl $4, %0\n .else\n movl $5, %0\n .endif" : "=r"(b));
    printf("%d %d\n", a, b);
}
