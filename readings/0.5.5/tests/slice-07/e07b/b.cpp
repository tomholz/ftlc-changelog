struct A { template <class T> int f(); template <class T> static int g(); };
template <> int A::f<int>() { return 7; }
template <> int A::g<int>() { return 8; }
