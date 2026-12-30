#ifndef T_H
#define T_H
struct O { template <class T> struct In; };
template <class T> struct O::In { T t; };
int take(O::In<int>& i);
#endif
