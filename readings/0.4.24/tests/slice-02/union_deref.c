#include <stdio.h>
/* A union member written through *& and read through another member. */
union U { int i; float f; };
__attribute__((noinline)) int f(union U* p, union U* q) {
    q->i = 1;
    *&p->f = 2.0f;
    return *&q->i;
}
__attribute__((noinline)) int g(union U* p, union U* q) {
    *&q->i = 1;
    *&p->f = 2.0f;
    return *&q->i;
}
int main(void) { union U u; printf("%x", (unsigned)f(&u, &u)); printf(" %x\n", (unsigned)g(&u, &u)); }
