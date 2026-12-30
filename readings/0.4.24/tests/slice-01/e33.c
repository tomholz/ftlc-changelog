#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef int (*fn)(void);
union U { void *raw; fn f; };
static int one(void) { return 1; }
volatile fn known = one;
int main(void) {
    static const unsigned char code[] = {0xb8, 7, 0, 0, 0, 0xc3}; /* mov eax, 7; ret */
    void *m = mmap(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (m == MAP_FAILED) return 2;
    memcpy(m, code, sizeof code);
    union U u;
    u.raw = m;
    printf("%d %d\n", u.f(), known());
    return 0;
}
