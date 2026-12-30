template <class T> struct S { int f(); static int g(); };
template <> int S<int>::f();
template <> int S<int>::g();
int other() { return S<int>().f() + S<int>::g(); }
