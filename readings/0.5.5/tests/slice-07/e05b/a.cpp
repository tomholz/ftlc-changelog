#include "box.h"
static int helper(...) { return 1; }
template <class T> int Box<T>::get() { return helper(T()); }
template <class T> template <class U> int Box<T>::conv(U u) { return helper(u); }
template struct Box<char>;
template int Box<char>::conv(int);
int from_a() { return Box<int>().get(); }
