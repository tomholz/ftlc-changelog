#include <cstdio>
struct S { unsigned a : 5, b : 6; };
static S s[2]; static int calls;
static S* where() { return &s[calls++ & 1]; }
int main() {
    asm("addl $3, %k0" : "+r"(where()->a));
    printf("%d %u %u\n", calls, s[0].a, s[1].a);
    int other;
    asm("movl $9, %k0\n\tmovl $1, %1" : "=&r"(where()->b), "=&r"(other));
    printf("%d %u %u %d\n", calls, s[0].b, s[1].b, other);
}
