#include <cstdio>
int main() {
    long v[16]; for (int i = 0; i < 16; ++i) v[i] = i + 1;
    long r = 0;
    asm("addq %1,%0\n\taddq %2,%0\n\taddq %3,%0\n\taddq %4,%0\n\taddq %5,%0\n\taddq %6,%0\n\taddq %7,%0\n\taddq %8,%0\n\t"
        "addq %9,%0\n\taddq %10,%0\n\taddq %11,%0\n\taddq %12,%0\n\taddq %13,%0\n\taddq %14,%0\n\taddq %15,%0\n\taddq %16,%0"
        : "+&r"(r) : "g"(v[0]), "g"(v[1]), "g"(v[2]), "g"(v[3]), "g"(v[4]), "g"(v[5]), "g"(v[6]), "g"(v[7]),
          "g"(v[8]), "g"(v[9]), "g"(v[10]), "g"(v[11]), "g"(v[12]), "g"(v[13]), "g"(v[14]), "g"(v[15]));
    printf("%ld\n", r);
}
