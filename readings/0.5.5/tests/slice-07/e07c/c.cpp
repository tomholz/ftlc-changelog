template <class T> struct S { int f(); static int g(); };
template <> int S<int>::f() { return 7; }
template <> int S<int>::g() { return 8; }
