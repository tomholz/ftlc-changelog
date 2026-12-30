struct A { template <class T> int f(); template <class T> static int g(); };
template <> int A::f<int>();
template <> int A::g<int>();
