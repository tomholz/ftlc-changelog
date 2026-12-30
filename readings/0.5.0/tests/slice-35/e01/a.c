int g(int), h(int), k(int);
int f(int x) {
  switch (__builtin_expect(x, 6)) {
    case 0: return g(1);
    case 1: return h(2);
    case 2: return k(3);
    case 3: return g(4);
    case 4: return h(5);
    case 5: return k(6);
    case 6: return g(7);
    case 7: return h(8);
    default: return 0;
  }
}
