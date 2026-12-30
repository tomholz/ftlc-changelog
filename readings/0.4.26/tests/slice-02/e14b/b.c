struct B { char w; };
struct B* get_it(struct B* b, int n) { b->w += n; return b; }
