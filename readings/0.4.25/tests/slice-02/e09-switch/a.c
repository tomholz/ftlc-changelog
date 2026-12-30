int f0(void), f1(void), f2(void), f3(void);
int pick(int x) {
  if (x == 0) return f0();
  if (x == 1) return f1();
  if (x == 2) return f2();
  if (x == 3) return f3();
  return 0;
}
