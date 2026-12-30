__attribute__((cold)) void f(float *a, const float *b, int n) {
  for (int i = 0; i < n; i++) a[i] = a[i] * b[i] + 1.0f;
}
