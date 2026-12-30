#ifndef T_H
#define T_H
struct O { template <class T> struct In; template <class T> class Pr; template <class T> int use(); };
template <class T> struct O::In { T t; int f(); };
template <class T> int O::In<T>::f() { return sizeof(T); }
template <class T> class O::Pr { public: In<T> i; };
template <class T> int O::use() { return Pr<T>().i.f(); }
#endif
