#include "box.h"
static int helper(...) { return 1; }
template <class T> int Box<T>::get() { return helper(T()); }
template struct Box<char>;
int from_a() { return Box<int>().get(); }
