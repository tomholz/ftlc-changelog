struct A2 { struct B *p; }; int fb(void); struct B { int x; }; int main(void) { struct B b = {3}; struct A2 a = {&b}; return a.p->x + fb() == 7 ? 0 : 1; }
