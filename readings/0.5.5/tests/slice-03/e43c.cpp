#include <cstdio>
template <class T> struct C {
    template <class U> struct In { U u[3]; };
    template <class U> static int size(In<U>*);
    int f();
    struct K { int g(); };
};
template <class T> int C<T>::f() { In<T> x; return sizeof x; }
template <class T> int C<T>::K::g() { In<char> x; return sizeof x; }
template <class T> template <class U> int C<T>::size(In<U>* p) { return sizeof(In<U>); }
int main() { C<int>::In<char> i; std::printf("%d %d %d\n", C<int>().f(), C<int>::K().g(), C<int>::size(&i)); }
