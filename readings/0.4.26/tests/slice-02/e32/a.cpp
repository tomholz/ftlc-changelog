struct S { int v; S(int a) : v(a) {} ~S() {} };
S mk(int a) { return S(a); }
int use(const S& s) { return s.v; }
int main() { int x; int r = use(mk(x)); return r ? 0 : 0; }
