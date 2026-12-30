struct T { int kind; int pad; long v; };
void f(struct T *t, int n) {
  for (int i = 0; i < n; i++) {
    int k = t[i].kind;
    if (k == 3) t[i].kind = k;
    else if (k == 4) t[i].kind = k;
  }
}
