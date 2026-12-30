struct S { int template; };
int get(void);
int get(void) { struct S s = {3}, *p = &s; s.template = 4; return p->template; }
