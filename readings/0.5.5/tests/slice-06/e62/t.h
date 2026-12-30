#ifdef EXTRA
inline int extra() { return EXTRA; }
#endif
template <class T> struct S { T v; int get() const; };
template <class T> int twice(T t) { return t * 2; }
template <class T> int S<T>::get() const { return v + 1; }
