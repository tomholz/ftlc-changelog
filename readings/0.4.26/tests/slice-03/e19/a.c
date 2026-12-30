void hit(int);
int step(int);
int find(const int *a, int k) {
  int left = 2, i = 0;
  do {
    if (a[i] == k) { hit(i); left = left - 1; }
    else i = step(i);
  } while (left > 0);
  return i;
}
