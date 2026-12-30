struct A { int x; };
int show(struct A* a, int k) { return a->x + k; }
int (*pick(void))(struct A*, int) { return show; }
