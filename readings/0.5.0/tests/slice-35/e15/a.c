int f(const char *s, int n) {
  int st = 0, c = 0;
  for (int i = 0; i < n; i++) {
    switch (st) {
      case 0: c += 3; st = s[i] == 'a' ? 1 : 2; break;
      case 1: c ^= 5; st = 2; break;
      case 2: c *= 7; st = 3; break;
      case 3: c -= 9; st = 0; break;
    }
  }
  return c;
}
