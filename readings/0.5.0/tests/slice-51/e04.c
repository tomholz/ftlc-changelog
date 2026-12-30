#include <stdio.h>
typedef unsigned __int128 u128;
int main(void) {
  volatile u128 v;
  unsigned long s = 88172645463325252ul, h = 5381;
  for (int i = 0; i < 128; i++)
    for (int k = 0; k < 20; k++) {
      s ^= s << 13, s ^= s >> 7, s ^= s << 17;
      u128 x = (u128)s << 64 | s * 31;
      v = k ? x >> i : (u128)1 << i;
      h = h * 33 + (unsigned)__builtin_clzg(v, -7);
      h = h * 33 + (unsigned)__builtin_ctzg(v, -9);
      h = h * 33 + (unsigned)__builtin_popcountg(v);
    }
  v = 0;
  printf("%lx %d %d %d\n", h, __builtin_clzg(v, -7), __builtin_ctzg(v, -9), __builtin_popcountg(v));
}
