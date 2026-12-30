struct A { virtual ~A() {} virtual int f() { return not_declared; } };
int g(int x) { return x; }
