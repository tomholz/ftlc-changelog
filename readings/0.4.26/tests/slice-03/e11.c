#include <stdio.h>
#include <xmmintrin.h>
int main(void) {
  __m128 v = _mm_setr_ps(1.5f, -2.75f, 40000.0f, -3.0f);
  __m64 r = _mm_cvtps_pi32(v), t = _mm_cvttps_pi32(v), s = _mm_cvtps_pi16(v);
  __m64 n = _mm_cvtsi32_si64(4);
  __m64 l = _mm_sll_pi16(_mm_set1_pi16(3), n), h = _mm_sra_pi32(_mm_set1_pi32(-256), n);
  float f[4], g[4];
  _mm_storeu_ps(f, _mm_cvtpi16_ps(_mm_setr_pi16(1, -2, 3, -4)));
  _mm_storeu_ps(g, _mm_cvtpi32_ps(v, _mm_setr_pi32(7, 8)));
  int a[2], b[2], d[2];
  short c[4];
  __builtin_memcpy(a, &r, 8); __builtin_memcpy(b, &t, 8); __builtin_memcpy(c, &s, 8); __builtin_memcpy(d, &h, 8);
  int low = _m_to_int(l);
  _mm_empty();
  printf("%d %d %d %d | %d %d %d %d | %x %d\n", a[0], a[1], b[0], b[1], c[0], c[1], c[2], c[3], low, d[0]);
  printf("%g %g %g %g | %g %g %g %g\n", f[0], f[1], f[2], f[3], g[0], g[1], g[2], g[3]);
  return 0;
}
