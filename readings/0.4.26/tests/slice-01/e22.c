#include <stdio.h>
#define T(x) _Generic((x), int: 'i', unsigned: 'u', long: 'l', unsigned long: 'L', default: '?')
enum E { A = 1, S1 = sizeof T(A), BIG = 0x100000000LL, C = 2, D, F = 3000000000u, S2 = sizeof(A) * 10 + sizeof(BIG),
         TA = T(A), TB = T(BIG), TC = T(C), TD = T(D), TF = T(F) };
int main(void) { printf("%d %d %c %c %c %c %c after %c\n", (int)S1, (int)S2, (int)TA, (int)TB, (int)TC, (int)TD, (int)TF, T(A)); }
