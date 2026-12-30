int f(int s) {
  int r;
  switch (s) {
    case 0: r = 31; break;
    case 1: r = 28; break;
    case 2: r = 77; break;
    case 3: r = 30; break;
    case 4: r = 12; break;
    case 5: r = 99; break;
    default: r = -4;
  }
  return r;
}
int g(int s, int a, int b) {
  switch (s) {
    case 0: return a + 5;
    case 1: return a + 9;
    case 2: return a + 31;
    case 3: return a + 2;
    case 4: return a + 40;
    case 5: return a + 7;
    default: return b;
  }
}
