#include "s.h"
template <class T> int pick(typename T::B* p) { return 2; }
template <class T> int pick(typename T::A* p) { return 1; }
template int pick<S>(S::A*);
template int pick<S>(S::B*);
