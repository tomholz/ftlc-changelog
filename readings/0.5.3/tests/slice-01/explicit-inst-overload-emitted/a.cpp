#include <cstddef>
template <class T> int pick(T) { return 1; }
template <class T> int pick(T*) { return 2; }
template int pick(int*);
