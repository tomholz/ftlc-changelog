template <class T> struct A { static int f() { return 1; } };
template <> int A<int>::f();
