template <class T> int pack(T, T) { return 10; }
#include "h.hpp"
template <class T> int pick(T, T) { return 20; }
int first() { return pick(1, 1) + pack(1, 1); }
