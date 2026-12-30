// Are the template arguments of a base class associated with an argument of the derived class?
#include <cstdio>
namespace n { struct A {}; template <class T> int probe(const T&) { return 1; } }
template <class T> struct Base {};
struct Derived : Base<n::A> {};
template <class T> concept found = requires(const T& t) { probe(t); };
int main() { std::printf("direct %d, through a base %d\n", found<Base<n::A>>, found<Derived>); }
