#include "a.h"
template <class T> int A<T>::f(T t) { return t + 10; }
template <class T> int A<T>::g(T t) { return t + 20; }
template struct A<int>;
