#include <cstdio>
template <class T> struct Peek { static T get(); };
template <class T> T Peek<T>::get() { extern T counter; return counter; }
int use(int x);
int main() { std::printf("%d %d\n", Peek<int>::get(), use(1)); }
