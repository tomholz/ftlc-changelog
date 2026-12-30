#include "t.h"
template <class T> T zero = T(9);
template int zero<int>;
int other() { return zero<long>; }
