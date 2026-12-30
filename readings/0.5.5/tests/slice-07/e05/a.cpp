#include "box.h"
template <class T> int Box<T>::get() { return 1; }
int from_a() { return Box<int>().get(); }
