#include "t.h"
namespace n {
template <class T> Box<T>::Box(T x) : v(x) {}
template <class T> Box<T>::~Box() { v = 0; }
template <class T> T Box<T>::get() const { return v; }
}
template n::Box<int>::Box(int);
template n::Box<int>::~Box();
template int n::Box<int>::get() const;
