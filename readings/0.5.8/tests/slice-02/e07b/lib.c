struct two { int a, b; };
int apply(int (*f)(struct two), int n) {
  struct two t = {n, n + 1};
  return f(t);
}
