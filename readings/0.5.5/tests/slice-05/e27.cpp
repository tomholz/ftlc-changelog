#include <cstdio>
#include <typeinfo>
namespace { struct A {}; namespace in { struct B {}; } template <class T> struct T1 {}; void fn() { struct L {}; puts(typeid(L).name()); } }
namespace out { namespace { struct C {}; auto lam() { return [] {}; } } }
template <class T> void show() { puts(__PRETTY_FUNCTION__); }
int main() {
    puts(typeid(A).name()); puts(typeid(in::B).name()); puts(typeid(out::C).name()); puts(typeid(T1<int>).name()); puts(typeid(A*).name()); fn();
}
