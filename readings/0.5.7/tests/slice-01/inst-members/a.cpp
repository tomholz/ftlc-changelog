#include "t.h"

template <class T> Box<T>::Box(T x) : v(x) {}
template <class T> Box<T>::~Box() { v = 0; }
template <class T> T Box<T>::get() const { return v; }

template Box<int>::Box(int);
template Box<int>::~Box();
template int Box<int>::get() const;
