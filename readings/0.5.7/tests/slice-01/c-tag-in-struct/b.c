struct A2 { struct B *p; }; struct B { double d; int k; }; int fb(void) { struct B b = {1.5, 4}; struct A2 a = {&b}; return a.p->k; }
