struct A { int v; A(int k) : v(k) {} A(const A& o) : v(o.v) {} ~A() {} };
int f(A& a) { return a.v; }
int main() { return f(({ A a(3); a; })) - 3; }
