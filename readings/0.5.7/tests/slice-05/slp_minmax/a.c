void f(int* restrict o, const int* a, const int* b) {
  o[0] = a[0] < b[0] ? a[0] : b[0];
  o[1] = a[1] < b[1] ? a[1] : b[1];
  o[2] = a[2] < b[2] ? a[2] : b[2];
  o[3] = a[3] < b[3] ? a[3] : b[3];
}
