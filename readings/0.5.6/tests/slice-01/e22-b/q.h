#ifndef Q_H
#define Q_H
template <class T> struct Q { T v; template <class U> Q(U u, int k); };
template <class T> template <class U> Q<T>::Q(U u, int k) : v(T(u) + k) {}
struct R { int v; template <class U> explicit R(U u) : v(int(u)) {} };
#endif
