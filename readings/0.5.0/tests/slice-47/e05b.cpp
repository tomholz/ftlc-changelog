#include <immintrin.h>
#include <cstdio>
int main() {
  float s[4] = {-1, 1, -1, 1}, t[4] = {-1, 1, 1, 1}, u[4] = {1, -1, 1, 1};
  __m128 a = _mm_loadu_ps(s), b = _mm_loadu_ps(t), c = _mm_loadu_ps(u);
  std::printf("%d%d%d %d%d%d %d%d%d\n", _mm_testz_ps(a, b), _mm_testc_ps(a, b), _mm_testnzc_ps(a, b),
              _mm_testz_ps(a, c), _mm_testc_ps(a, c), _mm_testnzc_ps(a, c),
              _mm_testz_ps(b, a), _mm_testc_ps(b, a), _mm_testnzc_ps(b, a));
}
